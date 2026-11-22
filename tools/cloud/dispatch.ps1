$ErrorActionPreference = 'Stop'
$env:Path = 'C:\dao\cli;C:\Program Files\nodejs;C:\Program Files\Python311;C:\Program Files\Git\cmd;' + $env:Path
$env:DAO_EXE = 'C:\dao\game\DAOrigins.exe'
$env:DAO_ADDRLIB = 'C:\dao\DAOAddressLibrary'
$env:CHAIN_CACHE = 'C:\dao\paragon-chain'
$env:PYTHONIOENCODING = 'utf-8'
Set-Location C:\dao\DAODecomp
# through cmd, so PowerShell never sees the dispatcher's stderr: with $ErrorActionPreference = 'Stop', Windows
# PowerShell 5 makes any line a job writes there fatal, ending the dispatcher and every job in flight (2026-11-21,
# under 64 concurrent jobs). Its stderr goes to a log on the VM instead.
$host_py = Join-Path $PSScriptRoot worker_host.py
cmd /c "python -u `"$host_py`" 2>>C:\dao\dispatch-err.log"
exit $LASTEXITCODE
