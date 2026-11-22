# Run on the VM: (re)create C:\dao\DAODecomp from the bundle in the bucket, keeping an unpacked third_party\.
$ErrorActionPreference = 'Stop'
$env:Path = 'C:\Program Files\Git\cmd;' + $env:Path
$env:GIT_TERMINAL_PROMPT = '0'
git config --global --add safe.directory '*'
$bucket = Invoke-RestMethod -Headers @{'Metadata-Flavor'='Google'} 'http://metadata.google.internal/computeMetadata/v1/instance/attributes/dao-bucket'
$b = 'C:\dao\dl\DAODecomp.bundle'
gcloud storage cp "$bucket/DAODecomp.bundle" $b
if (Test-Path C:\dao\repo-new) { Remove-Item -Recurse -Force C:\dao\repo-new }
git clone $b C:\dao\repo-new
if (Test-Path C:\dao\DAODecomp\third_party) { Move-Item C:\dao\DAODecomp\third_party C:\dao\repo-new\third_party }
if (Test-Path C:\dao\DAODecomp) { Remove-Item -Recurse -Force C:\dao\DAODecomp }
Move-Item C:\dao\repo-new C:\dao\DAODecomp
git -C C:\dao\DAODecomp log -1 --oneline
(Get-ChildItem C:\dao\DAODecomp\src -Recurse -Filter *.cpp).Count
