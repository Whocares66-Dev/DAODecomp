# First-boot setup of a DAODecomp worker VM (GCP runs it as windows-startup-script-ps1 on every boot; it skips
# what is already done). Log: C:\dao\provision.log.
param([switch]$RunnersOnly, [ValidatePattern('^\d+\.\d+\.\d+$')][string]$CodexVersion = '0.171.0')
$ErrorActionPreference = 'Continue'
New-Item -ItemType Directory -Force C:\dao | Out-Null
Start-Transcript -Append C:\dao\provision.log
function Get-Meta($k) { Invoke-RestMethod -Headers @{'Metadata-Flavor'='Google'} "http://metadata.google.internal/computeMetadata/v1/instance/attributes/$k" }
$dl = 'C:\dao\dl'; New-Item -ItemType Directory -Force $dl | Out-Null
function Get-File($url, $out) { if (-not (Test-Path $out)) { Invoke-WebRequest $url -OutFile $out -UseBasicParsing } }

function Install-Runners {
  # Install the pinned coordinator CLI and its Windows sandbox helpers together.
  $node = 'C:\Program Files\nodejs'
  if (-not (Test-Path "$node\npm.cmd")) {
    Get-File 'https://nodejs.org/dist/v22.23.2/node-v22.23.2-x64.msi' "$dl\node.msi"
    $install = Start-Process msiexec.exe -ArgumentList "/i $dl\node.msi /qn /norestart" -Wait -PassThru
    if ($install.ExitCode -notin 0,3010) { throw 'Node installation failed' }
  }
  $env:Path = "$node;C:\dao\cli;" + $env:Path
  if (-not (Test-Path C:\dao\cli\codex.cmd) -or ((& C:\dao\cli\codex.cmd --version) -ne "codex-cli $codexVersion")) {
    & "$node\npm.cmd" install --prefix C:\dao\cli --global "@openai/codex@$codexVersion"
    if ($LASTEXITCODE) { throw 'Codex installation failed' }
  }
  if ((& C:\dao\cli\codex.cmd --version) -ne "codex-cli $CodexVersion") { throw 'Codex version mismatch' }
  foreach ($runner in 'claude.exe','agy.exe') {
    if (Test-Path "$dl\$runner") { Copy-Item -LiteralPath "$dl\$runner" -Destination C:\dao\cli -Force -ErrorAction Stop }
  }
}
if ($RunnersOnly) {
  try { Install-Runners } finally { Stop-Transcript }
  exit 0
}
$bucket = Get-Meta 'dao-bucket'

# SSH for `gcloud compute ssh --tunnel-through-iap` (with the enable-windows-ssh=TRUE metadata): Windows' OpenSSH
# server and Google's key agent for it; the image has neither
if (-not (Get-Service sshd -ErrorAction SilentlyContinue)) {
  Add-WindowsCapability -Online -Name OpenSSH.Server~~~~0.0.1.0
  & googet -noconfirm=true install google-compute-engine-ssh
  Set-Service sshd -StartupType Automatic; Start-Service sshd
}

# Defender: the same exclusions as the main machine (docs/agent_results.md: compiles and Python were scanned again and again)
Add-MpPreference -ExclusionPath C:\dao, C:\toolchains, 'C:\Program Files\Python311'

if (-not (Test-Path 'C:\Program Files\Python311\python.exe')) {
  Get-File 'https://www.python.org/ftp/python/3.11.9/python-3.11.9-amd64.exe' "$dl\python.exe"
  Start-Process "$dl\python.exe" -ArgumentList '/quiet InstallAllUsers=1 PrependPath=1 Include_test=0' -Wait
}
if (-not (Test-Path 'C:\Program Files\Git\cmd\git.exe')) {
  Get-File 'https://github.com/git-for-windows/git/releases/download/v2.47.1.windows.2/Git-2.47.1.2-64-bit.exe' "$dl\git.exe"
  Start-Process "$dl\git.exe" -ArgumentList '/VERYSILENT /NORESTART' -Wait
}
if (-not (Test-Path C:\dao\vcredist.done)) {
  Get-File 'https://download.microsoft.com/download/8/B/4/8B42259F-5D70-43F4-AC2E-4B208FD8D66A/vcredist_x86.EXE' "$dl\vcredist2005.exe"
  Start-Process "$dl\vcredist2005.exe" -ArgumentList '/q' -Wait; New-Item C:\dao\vcredist.done | Out-Null
}
$env:Path = 'C:\Program Files\Python311;C:\Program Files\Python311\Scripts;C:\Program Files\Git\cmd;' + $env:Path
& python -m pip install --quiet capstone pefile psutil openai anthropic libclang

Install-Runners

# the repo is private: it comes as a git bundle from the bucket, never from GitHub (no credentials on the VM)
$env:GIT_TERMINAL_PROMPT = '0'
if (-not (Test-Path C:\dao\DAODecomp\.git)) {
  if (Test-Path C:\dao\DAODecomp) { Remove-Item -Recurse -Force C:\dao\DAODecomp }
  gcloud storage cp "$bucket/DAODecomp.bundle" "$dl\"; git clone "$dl\DAODecomp.bundle" C:\dao\DAODecomp
}
if (-not (Test-Path C:\toolchains\msvc8)) {
  gcloud storage cp "$bucket/toolchains.zip" "$dl\"; Expand-Archive "$dl\toolchains.zip" C:\toolchains -Force
}
if (-not (Test-Path C:\dao\DAODecomp\third_party) -and (gcloud storage ls "$bucket/third_party.zip" 2>$null)) {
  gcloud storage cp "$bucket/third_party.zip" "$dl\"; Expand-Archive "$dl\third_party.zip" C:\dao\DAODecomp\third_party -Force
}
if (-not (Test-Path C:\dao\game\DAOrigins.exe)) {
  New-Item -ItemType Directory -Force C:\dao\game | Out-Null; gcloud storage cp "$bucket/DAOrigins.exe" C:\dao\game\
}
if (-not (Test-Path C:\dao\paragon-chain\facts)) {
  gcloud storage cp "$bucket/chain.zip" "$dl\"; Expand-Archive "$dl\chain.zip" C:\dao\paragon-chain -Force
}
if (-not (Test-Path C:\dao\DAOAddressLibrary\data)) {
  gcloud storage cp "$bucket/addrlib.zip" "$dl\"; Expand-Archive "$dl\addrlib.zip" C:\dao\addrlib-tmp -Force
  New-Item -ItemType Directory -Force C:\dao\DAOAddressLibrary\build | Out-Null
  Move-Item C:\dao\addrlib-tmp\data C:\dao\DAOAddressLibrary\data
  Move-Item C:\dao\addrlib-tmp\for-decomp C:\dao\DAOAddressLibrary\build\for-decomp
}
[Environment]::SetEnvironmentVariable('DAO_ADDRLIB', 'C:\dao\DAOAddressLibrary', 'Machine')
[Environment]::SetEnvironmentVariable('CHAIN_CACHE', 'C:\dao\paragon-chain', 'Machine')
[Environment]::SetEnvironmentVariable('DAO_EXE', 'C:\dao\game\DAOrigins.exe', 'Machine')
New-Item -Force C:\dao\provision.done | Out-Null
Stop-Transcript
