# Capture the primary screen at its real (physical) resolution.
#
# The taskbar mod works in logical pixels - 1536x960 on this machine - but the panel
# is 3072x1920: 200% scaling. A screenshot taken without declaring DPI awareness is
# captured in logical pixels and then stretched by the compositor, which both blurs
# the icons and makes every measured coordinate wrong by the scale factor. This script
# declares per-monitor-v2 awareness first, so Bounds and CopyFromScreen are physical.
#
#   powershell -ExecutionPolicy Bypass -File tools\screenshot.ps1
#   powershell -ExecutionPolicy Bypass -File tools\screenshot.ps1 -TaskbarOnly
#
# Writes tmp\screen-full.png (or tmp\taskbar.png with -TaskbarOnly).

[CmdletBinding()]
param(
    [switch]$TaskbarOnly,
    [int]$TaskbarHeight = 110
)

$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot
$tmp = Join-Path $repo 'tmp'
New-Item -ItemType Directory -Path $tmp -Force | Out-Null

Add-Type -AssemblyName System.Windows.Forms
Add-Type -AssemblyName System.Drawing

# Declare DPI awareness before any bounds are read: this is what makes the numbers
# physical instead of logical.
if (-not ('DpiAwareness' -as [type])) {
    Add-Type -Namespace Win32 -Name DpiAwareness -MemberDefinition @'
[DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
[DllImport("user32.dll")] public static extern int GetSystemMetrics(int index);
'@
}
[Win32.DpiAwareness]::SetProcessDPIAware() | Out-Null

$bounds = ([System.Windows.Forms.Screen]::PrimaryScreen).Bounds
$width = $bounds.Width
$height = $bounds.Height
$top = 0
if ($TaskbarOnly) {
    $top = $height - $TaskbarHeight
    $height = $TaskbarHeight
}

$bitmap = New-Object System.Drawing.Bitmap([int]$width, [int]$height)
$graphics = [System.Drawing.Graphics]::FromImage($bitmap)
$graphics.CopyFromScreen($bounds.X, ($bounds.Y + $top), 0, 0, $bitmap.Size)
$name = if ($TaskbarOnly) { 'taskbar.png' } else { 'screen-full.png' }
$out = Join-Path $tmp $name
$bitmap.Save($out, [System.Drawing.Imaging.ImageFormat]::Png)
$graphics.Dispose()
$bitmap.Dispose()

$scale = $width / 1536
Write-Host "captured $($width)x$($height) physical (scale ~${scale}x) -> $out"
