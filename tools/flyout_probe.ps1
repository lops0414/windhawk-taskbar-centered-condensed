# Report whether the notification centre is open, and where its window is.
#
# Toggling it with Win+N twice opens and closes it, so a screenshot taken afterwards shows
# nothing and looks like a failure. This asks the window tree instead: the notification centre
# exposes a XAML group with the automation id `NotificationCenterGrid`, and UI Automation can see
# it across processes. Exit code 0 means open, 1 means closed.
#
#   powershell -ExecutionPolicy Bypass -File tools/flyout_probe.ps1
#   powershell -ExecutionPolicy Bypass -File tools/flyout_probe.ps1 -Screenshot tmp/flyout.png
param(
    [string]$Screenshot
)

Add-Type -AssemblyName UIAutomationClient
Add-Type -AssemblyName UIAutomationTypes

$condition = New-Object System.Windows.Automation.PropertyCondition(
    [System.Windows.Automation.AutomationElement]::AutomationIdProperty, 'NotificationCenterGrid')
$grid = [System.Windows.Automation.AutomationElement]::RootElement.FindFirst(
    [System.Windows.Automation.TreeScope]::Descendants, $condition)

if (-not $grid) {
    Write-Output 'notification centre: CLOSED'
    exit 1
}

$rect = $grid.Current.BoundingRectangle
Write-Output ('notification centre: OPEN  grid x={0} y={1} w={2} h={3}' -f
    [int]$rect.X, [int]$rect.Y, [int]$rect.Width, [int]$rect.Height)

# The owning window: walk up to the window that contains the grid.
$walker = [System.Windows.Automation.TreeWalker]::ControlViewWalker
$node = $grid
while ($node) {
    if ($node.Current.ControlType -eq [System.Windows.Automation.ControlType]::Window) {
        $wr = $node.Current.BoundingRectangle
        Write-Output ('window: x={0} y={1} w={2} h={3}  right={4}' -f
            [int]$wr.X, [int]$wr.Y, [int]$wr.Width, [int]$wr.Height, [int]$wr.Right)
        break
    }
    $node = $walker.GetParent($node)
}

if ($Screenshot) {
    Add-Type -AssemblyName System.Windows.Forms, System.Drawing
    if (-not ('Win32.Dpi' -as [type])) {
        Add-Type -Namespace Win32 -Name Dpi -MemberDefinition '[DllImport("user32.dll")] public static extern bool SetProcessDPIAware();'
    }
    [Win32.Dpi]::SetProcessDPIAware() | Out-Null
    $bounds = ([System.Windows.Forms.Screen]::PrimaryScreen).Bounds
    $bitmap = New-Object System.Drawing.Bitmap([int]$bounds.Width, [int]$bounds.Height)
    $graphics = [System.Drawing.Graphics]::FromImage($bitmap)
    $graphics.CopyFromScreen($bounds.X, $bounds.Y, 0, 0, $bitmap.Size)
    $bitmap.Save($Screenshot, [System.Drawing.Imaging.ImageFormat]::Png)
    $graphics.Dispose()
    $bitmap.Dispose()
    Write-Output "screenshot: $Screenshot"
}

exit 0
