# One Windows worker VM in GCP for DAODecomp (see docs/cloud.md). Nothing here runs by itself.
#   pwsh tools/cloud/vm.ps1 status|create|start|stop|delete|password|upload
# create: the VM (first boot runs tools/cloud/provision.ps1 from metadata). upload: the private bucket's inputs
# (C:\toolchains, third_party\, the exe) -- copies leave this machine, so only on the user's word.
param([Parameter(Mandatory)][ValidateSet('status','create','start','stop','delete','password','upload')][string]$Do,
      [string]$Name = 'dao-worker-1', [string]$Zone = 'us-central1-a', [string]$Machine = 'c2d-highcpu-32',
      [int]$DiskGb = 200, [switch]$Spot)
$ErrorActionPreference = 'Stop'
$g = 'C:\Program Files (x86)\Google\Cloud SDK\google-cloud-sdk\bin\gcloud.cmd'
$project = (& $g config get-value project 2>$null).Trim()
$bucket = "gs://$project-dao-inputs"
$repo = Split-Path (Split-Path $PSScriptRoot)
switch ($Do) {
  'status'   { & $g compute instances list --filter="name=$Name" --format="table(name,zone.basename(),machineType.basename(),status,networkInterfaces[0].accessConfigs[0].natIP)" }
  'create'   {
    $extra = @(); if ($Spot) { $extra = @('--provisioning-model=SPOT', '--instance-termination-action=STOP') }
    & $g compute instances create $Name --zone=$Zone --machine-type=$Machine `
        --image-family=windows-2022 --image-project=windows-cloud `
        --boot-disk-size="${DiskGb}GB" --boot-disk-type=pd-ssd `
        --scopes=storage-ro,logging-write --tags=dao-worker `
        --metadata-from-file=windows-startup-script-ps1="$PSScriptRoot\provision.ps1" `
        --metadata=dao-bucket=$bucket @extra
  }
  'start'    { & $g compute instances start $Name --zone=$Zone }
  'stop'     { & $g compute instances stop $Name --zone=$Zone }
  'delete'   { & $g compute instances delete $Name --zone=$Zone --quiet }
  'password' { & $g compute reset-windows-password $Name --zone=$Zone --user=dao --quiet }
  'upload'   {
    if (-not (& $g storage buckets describe $bucket 2>$null)) {
      & $g storage buckets create $bucket --location=us-central1 --uniform-bucket-level-access --public-access-prevention
    }
    $tmp = Join-Path $repo 'build\cloud'; New-Item -ItemType Directory -Force $tmp | Out-Null
    # only what the checker uses: not C:\toolchains\dl (5.6 GB of original downloads)
    Compress-Archive -Path C:\toolchains\msvc8, C:\toolchains\msvc8-kb971090, C:\toolchains\msvc8-kb2538218, C:\toolchains\physx281 -DestinationPath "$tmp\toolchains.zip" -Force
    if (Test-Path "$repo\third_party") { Compress-Archive -Path "$repo\third_party\*" -DestinationPath "$tmp\third_party.zip" -Force }
    # Ghidra's facts and vtables stores, and addr-lib-agent's tables (files, not its private repo)
    Compress-Archive -Path "$env:LOCALAPPDATA\paragon-chain\facts", "$env:LOCALAPPDATA\paragon-chain\vtables" -DestinationPath "$tmp\chain.zip" -Force
    Compress-Archive -Path C:\project\DAOAddressLibrary\data, C:\project\DAOAddressLibrary\build\for-decomp -DestinationPath "$tmp\addrlib.zip" -Force
    # the repo is private: its committed history goes as a bundle (no build/ state, nothing untracked)
    git -C $repo bundle create "$tmp\DAODecomp.bundle" master
    & $g storage cp "$tmp\*.zip" "$tmp\DAODecomp.bundle" "$bucket/"
    & $g storage cp 'C:\project\DAOAddressLibrary\game\gog\DAOrigins.exe' "$bucket/DAOrigins.exe"
  }
}
