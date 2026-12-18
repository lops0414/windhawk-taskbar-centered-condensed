# Record what the dock actually does, as a frame sequence, so a claim about it can be checked
# frame by frame instead of trusted.
#
#   powershell -ExecutionPolicy Bypass -File tools\record_screen.ps1 -Out tmp\dock-frames -Seconds 30
#
# Only the taskbar strip is captured: the dock lives there, the frames stay small enough to inspect
# hundreds of them, and a full-screen capture is 3072x1920 per frame. DPI awareness is declared
# before any bounds are read (R14), so a frame is physical pixels and every number in it can be
# compared with the mod's own model, which works in logical pixels at scale 2.
#
# Frames land as frame_00000.png ... in -Out; encode them with ffmpeg:
#   ffmpeg -y -framerate 20 -i frame_%05d.png -c:v libx264 -pix_fmt yuv420p dock.mp4

[CmdletBinding()]
param(
    [string]$Out = 'tmp\dock-frames',
    [int]$Seconds = 30,
    [int]$Fps = 20,
    [int]$StripHeight = 110,
    # 0 records the whole screen; >1 records at 1/N of the physical size (a full 3072x1920
    # frame sequence is gigabytes, and the dock is still readable at half size).
    [int]$Downscale = 1
)

$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot
if (-not [System.IO.Path]::IsPathRooted($Out)) {
    $Out = Join-Path $repo $Out
}
if (Test-Path $Out) {
    Remove-Item $Out -Recurse -Force
}
New-Item -ItemType Directory -Path $Out -Force | Out-Null

Add-Type -AssemblyName System.Windows.Forms
Add-Type -AssemblyName System.Drawing

if (-not ('DpiAwareness' -as [type])) {
    Add-Type -Namespace Win32 -Name DpiAwareness -MemberDefinition @'
[DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
'@
}
[Win32.DpiAwareness]::SetProcessDPIAware() | Out-Null

$bounds = ([System.Windows.Forms.Screen]::PrimaryScreen).Bounds
$full = $StripHeight -le 0
$width = $bounds.Width
$height = if ($full) { $bounds.Height } else { [Math]::Min($StripHeight, $bounds.Height) }
$top = $bounds.Height - $height

# Always grab at physical size, then shrink for storage when asked: CopyFromScreen needs the real
# coordinates, while the downscale only exists to keep the frame sequence small.
$source = New-Object System.Drawing.Bitmap([int]$width, [int]$height)
$graphics = [System.Drawing.Graphics]::FromImage($source)
$divisor = [Math]::Max(1, $Downscale)
$outWidth = [int]($width / $divisor)
$outHeight = [int]($height / $divisor)
$bitmap = New-Object System.Drawing.Bitmap($outWidth, $outHeight)
$scale = [System.Drawing.Graphics]::FromImage($bitmap)
$scale.InterpolationMode = [System.Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
$interval = [Math]::Max(1, [int](1000 / $Fps))
$clock = [System.Diagnostics.Stopwatch]::StartNew()
$index = 0
while ($clock.Elapsed.TotalSeconds -lt $Seconds) {
    $graphics.CopyFromScreen($bounds.X, ($bounds.Y + $top), 0, 0, $source.Size)
    if ($divisor -eq 1) {
        $path = Join-Path $Out ('frame_{0:D5}.png' -f $index)
        $source.Save($path, [System.Drawing.Imaging.ImageFormat]::Png)
    } else {
        $scale.DrawImage($source, 0, 0, $outWidth, $outHeight)
        $path = Join-Path $Out ('frame_{0:D5}.png' -f $index)
        $bitmap.Save($path, [System.Drawing.Imaging.ImageFormat]::Png)
    }
    $index++
    $due = $index * $interval
    $sleep = $due - $clock.ElapsedMilliseconds
    if ($sleep -gt 0) {
        Start-Sleep -Milliseconds $sleep
    }
}
$graphics.Dispose()
$scale.Dispose()
$source.Dispose()
$bitmap.Dispose()
Write-Host "captured $index frames ($($width)x$($height) physical -> $($outWidth)x$($outHeight), ${Fps} fps target) -> $Out"
