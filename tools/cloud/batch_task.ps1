param([ValidateSet('install','start','stop','query')][string]$Action)
$ErrorActionPreference = 'Stop'
$folder = 'C:\dao\batch'
$task = 'DAODecomp-Batch'
$env:Path = 'C:\dao\cli;C:\Program Files\nodejs;C:\Program Files\Python311;C:\Program Files\Git\cmd;' + $env:Path
if ($Action -eq 'install' -and -not (Get-ScheduledTask -TaskName $task -ErrorAction SilentlyContinue)) {
    $user = [System.Security.Principal.WindowsIdentity]::GetCurrent().Name
    $principal = New-ScheduledTaskPrincipal -UserId $user -LogonType S4U -RunLevel Limited
    foreach ($path in 'C:\dao\batch','C:\dao\DAODecomp','C:\dao\DAOAddressLibrary','C:\dao\paragon-chain') {
        & icacls.exe $path /grant "${user}:(OI)(CI)M" | Out-Null
        if ($LASTEXITCODE) { throw 'Could not grant the task account write access to the VM working directories' }
    }
    $exec = New-ScheduledTaskAction -Execute 'C:\Program Files\Python311\python.exe' -Argument "-u $folder\batch_host.py serve" -WorkingDirectory $folder
    $trigger = New-ScheduledTaskTrigger -AtStartup
    $settings = New-ScheduledTaskSettingsSet -StartWhenAvailable -MultipleInstances IgnoreNew -ExecutionTimeLimit ([TimeSpan]::Zero) -RestartCount 999 -RestartInterval (New-TimeSpan -Minutes 1)
    Register-ScheduledTask -TaskName $task -Action $exec -Principal $principal -Trigger $trigger -Settings $settings -Force | Out-Null
}
if ($Action -eq 'start' -and (Test-Path -LiteralPath "$folder\stopped")) { Remove-Item -LiteralPath "$folder\stopped" }
if ($Action -in 'install','start') {
    if ((Get-ScheduledTask -TaskName $task).State -ne 'Running') { Start-ScheduledTask -TaskName $task }
}
if ($Action -eq 'stop') {
    New-Item -Force -ItemType File "$folder\stopped" | Out-Null
}
if ($Action -eq 'query') {
    Get-ScheduledTask -TaskName $task | Select-Object TaskName,State | Format-Table
    Get-ScheduledTaskInfo -TaskName $task | Select-Object LastRunTime,LastTaskResult | Format-Table
}
