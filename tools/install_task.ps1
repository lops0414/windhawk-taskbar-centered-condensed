# Register a scheduled task that deploys the mod with elevated rights.
#
# Windows refuses to create a "run with highest privileges" task from a
# non-elevated process (verified: "Access is denied"), so this registration is the
# one and only elevated step. After it, any non-elevated shell can deploy with
#
#     Start-ScheduledTask -TaskName WindhawkDeploy
#
# which runs tools\deploy_windhawk.ps1 as this user with full rights and no UAC
# prompt, because the task - not the caller - carries the elevation.
#
#   powershell -ExecutionPolicy Bypass -File tools\install_task.ps1
#   powershell -ExecutionPolicy Bypass -File tools\install_task.ps1 -Remove

[CmdletBinding()]
param(
    [switch]$Remove,
    [string]$TaskName = 'WindhawkDeploy'
)

$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot
$deploy = Join-Path $repo 'tools\deploy_windhawk.ps1'

$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = New-Object Security.Principal.WindowsPrincipal($identity)
if (-not $principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
    throw 'Registering an elevated task needs administrator rights once. ' +
          'Right-click PowerShell -> Run as administrator, then run this script.'
}

if ($Remove) {
    Unregister-ScheduledTask -TaskName $TaskName -Confirm:$false -ErrorAction SilentlyContinue
    Write-Host "removed task $TaskName"
    return
}

if (-not (Test-Path $deploy)) { throw "missing: $deploy" }

$action = New-ScheduledTaskAction -Execute 'powershell.exe' `
    -Argument "-NoProfile -ExecutionPolicy Bypass -File `"$deploy`""
# Interactive logon keeps the task tied to this user's session (the deploy restarts
# explorer.exe, which must run in the user's session, not in session 0).
$principalInfo = New-ScheduledTaskPrincipal -UserId "$env:USERDOMAIN\$env:USERNAME" `
    -RunLevel Highest -LogonType Interactive
$settings = New-ScheduledTaskSettingsSet -AllowStartIfOnBatteries `
    -DontStopIfGoingOnBatteries -ExecutionTimeLimit (New-TimeSpan -Minutes 10) `
    -MultipleInstances IgnoreNew

Register-ScheduledTask -TaskName $TaskName -Action $action -Principal $principalInfo `
    -Settings $settings -Force | Out-Null

Write-Host "registered task $TaskName (RunLevel Highest, user $env:USERNAME)"
Write-Host ''
Write-Host 'from now on, any shell (no elevation) can deploy with:' -ForegroundColor Cyan
Write-Host "  Start-ScheduledTask -TaskName $TaskName"
Write-Host ''
Write-Host 'the deploy log lands in the Windhawk Log output channel; read it with:' -ForegroundColor Cyan
Write-Host '  python tools\windhawk_log.py --layout --tail 6'
