$ErrorActionPreference = 'Stop'
$env:Path = 'C:\Program Files\Python311;C:\Program Files\Git\cmd;' + $env:Path
$env:DAO_EXE = 'C:\dao\game\DAOrigins.exe'
$env:DAO_ADDRLIB = 'C:\dao\DAOAddressLibrary'
$env:CHAIN_CACHE = 'C:\dao\paragon-chain'
$env:PYTHONIOENCODING = 'utf-8'
Set-Location C:\dao\DAODecomp
& python -u (Join-Path $PSScriptRoot worker_host.py)
exit $LASTEXITCODE
