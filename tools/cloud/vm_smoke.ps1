# Run on the VM: the smoke test over exactly the files of the main machine's result (C:\dao\smoke-local.json).
$ErrorActionPreference = 'Continue'
$env:Path = 'C:\Program Files\Python311;C:\Program Files\Git\cmd;' + $env:Path
$env:DAO_EXE = 'C:\dao\game\DAOrigins.exe'; $env:DAO_ADDRLIB = 'C:\dao\DAOAddressLibrary'; $env:CHAIN_CACHE = 'C:\dao\paragon-chain'
Set-Location C:\dao\DAODecomp
New-Item -ItemType Directory -Force tools\cloud, build\out | Out-Null
Copy-Item C:\dao\smoke.py tools\cloud\smoke.py -Force
$t = Get-Date
python tools\cloud\smoke.py --like C:\dao\smoke-local.json --jobs 8 --out C:\dao\smoke-vm.json 2>&1
'{0:N0} s' -f ((Get-Date) - $t).TotalSeconds
