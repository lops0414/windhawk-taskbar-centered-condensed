# Deploy the assembled mod into Windhawk without the GUI.
#
# Windhawk keeps the installed mod DLL name in the registry and the source in
# ProgramData, so installing needs administrator rights. Run this once from an
# elevated PowerShell; after that `tools/windhawk_log.py` reads the live log and the
# edit/build/inspect loop is headless.
#
#   powershell -ExecutionPolicy Bypass -File tools\deploy_windhawk.ps1
#   powershell -ExecutionPolicy Bypass -File tools\deploy_windhawk.ps1 -NoExplorerRestart
#
# Steps: build with Windhawk's own toolchain -> copy the DLL next to the installed
# one -> point LibraryFileName at it -> refresh the stored source -> restart
# explorer.exe so the mod reloads.

[CmdletBinding()]
param(
    [switch]$NoExplorerRestart,
    [string]$ModId = 'local@taskbar-dock-like',
    [string]$Architecture = '64'
)

# Read-only sanity check, run on every invocation: the shell only treats a .lnk as an
# IShellLink when lnkfile carries IsShortcut (empty REG_SZ). Without it every shortcut on
# the machine fails with ERROR_NO_ASSOCIATION 1155, so a deploy that silently continues
# leaves the user with a broken desktop. Never repairs anything - the fix is a deliberate
# privileged write, see AGENTS.md R33.
$lnkKey = Get-Item 'Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Classes\lnkfile' -ErrorAction SilentlyContinue
$lnkNames = if ($lnkKey) { $lnkKey.GetValueNames() } else { @() }
if (-not ($lnkNames -contains 'IsShortcut')) {
    $lnkWarning = 'deploy: HKCR\lnkfile IsShortcut missing (read-only check; fix manually per AGENTS.md R33)'
    Write-Warning $lnkWarning
    "$(Get-Date -Format o) $lnkWarning" | Add-Content (Join-Path $env:TEMP 'windock-deploy-prewarn.log')
}

# Test helper: ending the engine session unloads the engine from every process it is in
# (see service.cpp), which is the only way to observe the mod's unload path without killing
# explorer. Driven by a marker file, so the normal deploy path is untouched:
#   "exit"  -> stop the engine (every mod unloads in place) and leave it stopped
#   "start" -> start it again
# Screenshots are taken from the interactive session, not here: a scheduled task has no desktop.
$settingFile = Join-Path $env:TEMP 'windock-setting.txt'
if (Test-Path $settingFile) {
    $line = (Get-Content $settingFile -Raw).Trim()
    Remove-Item $settingFile -Force
    $path = 'HKLM:\SOFTWARE\Windhawk\Engine\Mods\local@taskbar-dock-like\Settings'
    $key = 'HKLM:\SOFTWARE\Windhawk\Engine\Mods\local@taskbar-dock-like'
    # Several assignments separated by '|' are applied in order, with a short pause between them, so
    # a toggle storm - including toggles that land mid-animation - can be driven from one run.
    foreach ($part in ($line -split '\|')) {
        if (-not $part.Trim()) { continue }
        $name, $value = $part.Trim() -split '=', 2
        Set-ItemProperty -Path $path -Name $name -Value ([int]$value)
        Set-ItemProperty -Path $key -Name 'SettingsChangeTime' -Value ([int](Get-Date -UFormat %s))
        Write-Host "$name=$value"
        Start-Sleep -Milliseconds 400
    }
    exit 0
}

$logToggle = Join-Path $env:TEMP 'windock-log-toggle.txt'
if (Test-Path $logToggle) {
    $value = if ((Get-Content $logToggle -Raw).Trim() -eq 'off') { 0 } else { 1 }
    Remove-Item $logToggle -Force
    Set-ItemProperty -Path 'HKLM:\SOFTWARE\Windhawk\Engine\Mods\local@taskbar-dock-like' -Name 'LoggingEnabled' -Value $value
    Write-Host "LoggingEnabled=$value"
    exit 0
}

$engineControl = Join-Path $env:TEMP 'windock-engine-control.txt'
if (Test-Path $engineControl) {
    $action = (Get-Content $engineControl -Raw).Trim()
    Remove-Item $engineControl -Force
    $windhawkExe = 'D:\Apps\Windhawk\windhawk.exe'
    $controlLog = Join-Path $env:TEMP 'windock-engine-control.log'
    "action=$action $(Get-Date -Format o)" | Set-Content $controlLog
    try {
        if ($action -eq 'exit') {
            & $windhawkExe -exit -wait 2>&1 | Add-Content $controlLog
            "exit=$LASTEXITCODE" | Add-Content $controlLog
        } elseif ($action -eq 'start') {
            Start-Process -FilePath $windhawkExe -ArgumentList '-tray-only'
            'started' | Add-Content $controlLog
        }
    } catch {
        "error: $_" | Add-Content $controlLog
    }
    exit 0
}

$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot
$windhawk = Join-Path $env:ProgramData 'Windhawk'
$engineMods = Join-Path $windhawk "Engine\Mods\$Architecture"
$modsSource = Join-Path $windhawk 'ModsSource'
$registryKey = "HKLM:\SOFTWARE\Windhawk\Engine\Mods\$ModId"
$sourceFile = Join-Path $repo 'assembled-mod.cpp'

function Assert-Administrator {
    $identity = [Security.Principal.WindowsIdentity]::GetCurrent()
    $principal = New-Object Security.Principal.WindowsPrincipal($identity)
    if (-not $principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
        throw 'This script needs administrator rights (it writes ProgramData and HKLM). ' +
              'Right-click PowerShell -> Run as administrator, then run it again.'
    }
}

function Assert-Paths {
    foreach ($path in @($sourceFile, $engineMods, $modsSource)) {
        if (-not (Test-Path $path)) { throw "missing: $path" }
    }
    if (-not (Test-Path $registryKey)) {
        throw "mod is not installed yet: $registryKey (install it once from the Windhawk GUI)"
    }
}

Assert-Administrator
Assert-Paths

# Rollback path: a marker file names an already installed DLL to pin, instead of building the
# working tree. The scheduled task is the only elevated entry point, so the same script has to be
# able to put a previous build back without a compile - that is the difference between "the
# experiment is in the tree" and "the user has to live with it".
$pinFile = Join-Path $env:TEMP 'windock-use-dll.txt'
$pinDll = $null
if (Test-Path $pinFile) {
    $pinDll = (Get-Content $pinFile -Raw).Trim()
    Remove-Item $pinFile -Force
    if (-not $pinDll) { throw 'windock-use-dll.txt is empty' }
    $pinPath = Join-Path $engineMods $pinDll
    if (-not (Test-Path $pinPath)) { throw "missing: $pinPath" }
    Write-Host "== pin an installed build: $pinDll ==" -ForegroundColor Cyan
    Set-ItemProperty -Path $registryKey -Name LibraryFileName -Value $pinDll
}

if (-not $pinDll) {
Write-Host '== build ==' -ForegroundColor Cyan
Push-Location $repo
try {
    # --release mirrors Windhawk's own build_compile_args (engine windhawk.lib,
    # -O2 -s, WH_MOD_ID/WH_MOD_VERSION). Without it the DLL is the editor
    # configuration, which logs nothing and the engine will not run.
    python tools\check_compile.py --release
    if ($LASTEXITCODE -ne 0) { throw 'check_compile.py --release failed; not deploying' }
} finally {
    Pop-Location
}
$builtDll = Join-Path $repo 'tmp\check-mod.dll'
if (-not (Test-Path $builtDll)) { throw "build output missing: $builtDll" }

Write-Host '== install ==' -ForegroundColor Cyan
function Ensure-Settings {
    # A mod registered outside the GUI has no Settings subkey, and every setting then reads as zero
    # (TaskbarHeight = 0 collapses the taskbar). Seed the defaults from mod-settings.yml; values that
    # already exist are left alone.
    $settingsKey = Join-Path $registryKey 'Settings'
    if (-not (Test-Path $settingsKey)) { New-Item -Path $settingsKey -Force | Out-Null }
    # The tuned profile comes first (tools/mod-settings-profile.txt mirrors the values this machine
    # actually runs with); mod-settings.yml only fills in anything the profile does not name.
    $sources = @()
    $profile = Join-Path $repo 'tools\mod-settings-profile.txt'
    if (Test-Path $profile) { $sources += $profile }
    $sources += (Join-Path $repo 'mod-parts\mod-settings.yml')
    foreach ($source in $sources) {
        if (-not (Test-Path $source)) { throw "missing: $source" }
        foreach ($line in Get-Content $source) {
            if ($line -match '^#') { continue }
            if ($line -match '^[-]?\s*(\S+)[:=]\s*(.*)$') {
                $name = $Matches[1]
                $value = $Matches[2].Trim()
                if ($value -eq 'true') { $value = '1' }
                elseif ($value -eq 'false') { $value = '0' }
                if (-not (Get-ItemProperty -Path $settingsKey -Name $name -ErrorAction SilentlyContinue)) {
                    Set-ItemProperty -Path $settingsKey -Name $name -Value $value -Type String
                }
            }
        }
    }
    Write-Host "settings seeded from the profile and mod-settings.yml"
}
Ensure-Settings
# The user's own choice on this machine: widget on the leftmost side and 40 px horizontal padding.
Set-ItemProperty -Path (Join-Path $registryKey 'Settings') -Name WidgetLeftmost -Value '1' -Type String
Set-ItemProperty -Path (Join-Path $registryKey 'Settings') -Name TaskbarBackgroundHorizontalPadding -Value '40' -Type String
$version = (Get-ItemProperty -Path $registryKey -Name Version).Version
$suffix = Get-Random -Minimum 100000 -Maximum 999999
$dllName = "$ModId" + "_$version" + "_$suffix.dll"
$dllPath = Join-Path $engineMods $dllName
Copy-Item $builtDll $dllPath -Force
Set-ItemProperty -Path $registryKey -Name LibraryFileName -Value $dllName
Write-Host "installed $dllName"

# Keep the stored source in sync so the GUI editor shows what is installed.
Copy-Item $sourceFile (Join-Path $modsSource "$ModId.wh.cpp") -Force
Write-Host 'refreshed ModsSource'
}

# The engine caches the mod list when its service starts, so changing
# LibraryFileName alone does nothing: the service has to re-read it, and then
# explorer has to start so the mod gets injected into a fresh process.
Write-Host '== reload ==' -ForegroundColor Cyan
$service = Get-Service -Name 'Windhawk' -ErrorAction SilentlyContinue
if ($service) {
    Restart-Service -Name 'Windhawk' -Force
    Write-Host 'Windhawk service restarted'
    Start-Sleep -Milliseconds 1500
} else {
    Write-Warning 'Windhawk service not found; only explorer will be restarted'
}

if ($NoExplorerRestart) {
    Write-Host 'explorer restart skipped; the mod reloads on the next explorer start'
} else {
    # Arm the one-shot tree dump right before the restart, so the fresh explorer is
    # the process that consumes it. Arming it earlier loses the marker to the old
    # explorer, which still runs the previous DLL.
    $marker = Join-Path $env:TEMP 'windock-dump-tree'
    New-Item -ItemType File -Path $marker -Force | Out-Null
    $dumpFile = Join-Path $env:TEMP 'windock-xaml-dump.txt'
    Remove-Item $dumpFile -ErrorAction SilentlyContinue

    # ShellExperienceHost hosts the notification/control centre flyouts and does NOT restart
    # with explorer: it keeps running the DLL it loaded at its own start, so a deploy that
    # only restarts explorer leaves the flyout code stale. Windows restarts it on demand.
    Get-Process -Name ShellExperienceHost -ErrorAction SilentlyContinue |
        Stop-Process -Force -ErrorAction SilentlyContinue
    Stop-Process -Name explorer -Force -ErrorAction SilentlyContinue
    Start-Sleep -Milliseconds 1500
    if (-not (Get-Process -Name explorer -ErrorAction SilentlyContinue)) {
        Start-Process explorer.exe
    }
    Start-Sleep -Milliseconds 3000
    Write-Host 'explorer restarted'
}

# Verify instead of assuming: the DLL has to be mapped into explorer.
Write-Host '== verify ==' -ForegroundColor Cyan
$mapped = @()
try {
    $mapped = (Get-Process -Name explorer -ErrorAction SilentlyContinue).Modules |
        Where-Object { $_.ModuleName -like "$ModId*" }
} catch {
    Write-Warning "cannot enumerate explorer modules: $($_.Exception.Message)"
}
if ($mapped) {
    Write-Host "loaded: $($mapped[0].ModuleName)" -ForegroundColor Green
} else {
    Write-Warning ("mod DLL is not mapped into explorer. Check that the mod is enabled " +
                   "and that its Include list covers explorer.exe.")
}

if (Test-Path $dumpFile) {
    $lines = (Get-Content $dumpFile).Count
    Write-Host "xaml dump: $dumpFile ($lines lines)" -ForegroundColor Green
} else {
    Write-Host "xaml dump: not written (marker was $marker)" -ForegroundColor Yellow
}

Write-Host ''
Write-Host 'next:' -ForegroundColor Cyan
Write-Host '  python -c "import os,tempfile;open(os.path.join(tempfile.gettempdir(),''windock-dump-tree''),''w'').close()"'
Write-Host '  python tools\windhawk_log.py --layout --tail 4'
Write-Host '  python tools\windhawk_log.py --dump'
Write-Host '  python tools\xaml_tree.py tmp\xaml-dump.log'
