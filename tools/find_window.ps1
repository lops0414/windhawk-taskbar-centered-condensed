# List visible top-level windows by class name, with their handles and rectangles.
#
#   powershell -ExecutionPolicy Bypass -File tools/find_window.ps1 -ClassName ControlCenterWindow
#   powershell -ExecutionPolicy Bypass -File tools/find_window.ps1 -ClassName Windows.UI.Core.CoreWindow -MinWidth 200
param(
    [Parameter(Mandatory = $true)][string]$ClassName,
    [int]$MinWidth = 0,
    [int]$MinHeight = 0
)

Add-Type -Namespace W -Name Win -MemberDefinition @'
public delegate bool EnumProc(IntPtr hWnd, IntPtr lParam);
[DllImport("user32.dll")] public static extern bool EnumWindows(EnumProc cb, IntPtr p);
[DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr h);
[DllImport("user32.dll", CharSet = CharSet.Unicode)] public static extern int GetClassName(IntPtr h, System.Text.StringBuilder sb, int n);
[DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out RECT r);
[DllImport("user32.dll")] public static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
[StructLayout(LayoutKind.Sequential)] public struct RECT { public int Left, Top, Right, Bottom; }
'@

$results = New-Object System.Collections.ArrayList
$callback = [W.Win+EnumProc] {
    param($h, $l)
    if (-not [W.Win]::IsWindowVisible($h)) { return $true }
    $sb = New-Object System.Text.StringBuilder 256
    [W.Win]::GetClassName($h, $sb, 256) | Out-Null
    if ($sb.ToString() -ne $ClassName) { return $true }
    $rect = New-Object W.Win+RECT
    [W.Win]::GetWindowRect($h, [ref]$rect) | Out-Null
    $w = $rect.Right - $rect.Left
    $hgt = $rect.Bottom - $rect.Top
    if ($w -lt $MinWidth -or $hgt -lt $MinHeight) { return $true }
    $pid2 = 0
    [W.Win]::GetWindowThreadProcessId($h, [ref]$pid2) | Out-Null
    $proc = (Get-Process -Id $pid2 -ErrorAction SilentlyContinue).ProcessName
    [void]$results.Add(('hwnd={0} {1}x{2} at {3},{4} proc={5}' -f
        $h.ToInt64(), $w, $hgt, $rect.Left, $rect.Top, $proc))
    return $true
}
[W.Win]::EnumWindows($callback, [IntPtr]::Zero) | Out-Null

if ($results.Count -eq 0) {
    Write-Output "no visible window with class $ClassName"
} else {
    $results | ForEach-Object { Write-Output $_ }
}
