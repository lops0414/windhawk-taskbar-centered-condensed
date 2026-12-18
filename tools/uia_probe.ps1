# Ask UI Automation where the taskbar's buttons actually are.
#
# Geometry from the XAML tree only describes layout; what receives a click is the element's
# bounding rectangle as UIA reports it. This prints those rectangles so an overlap between the
# widget host and the start button can be confirmed or ruled out with numbers instead of
# arithmetic on layout offsets.
Add-Type -AssemblyName UIAutomationClient
Add-Type -AssemblyName UIAutomationTypes

$root = [System.Windows.Automation.AutomationElement]::RootElement
$cond = New-Object System.Windows.Automation.PropertyCondition(
    [System.Windows.Automation.AutomationElement]::ClassNameProperty, 'Shell_TrayWnd')
$tray = $root.FindFirst([System.Windows.Automation.TreeScope]::Children, $cond)
if (-not $tray) {
    Write-Output 'tray not found'
    exit 1
}

$all = $tray.FindAll([System.Windows.Automation.TreeScope]::Descendants,
                     [System.Windows.Automation.Condition]::TrueCondition)
Write-Output "descendants: $($all.Count)"

for ($i = 0; $i -lt $all.Count; $i++) {
    $e = $all[$i]
    $r = $e.Current.BoundingRectangle
    if ($r.Width -le 0) { continue }
    # buttons on the taskbar are between roughly one and three icon widths
    if ($r.Width -ge 30 -and $r.Width -le 300) {
        $cls = $e.Current.ClassName
        $name = $e.Current.Name
        Write-Output ("{0,-40} {1,-24} x={2,6} w={3,5} right={4,6}" -f $cls, $name,
                      [int]$r.X, [int]$r.Width, [int]$r.Right)
    }
}
