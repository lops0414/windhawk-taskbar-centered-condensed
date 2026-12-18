# Dump the UI Automation tree of one window.
#
# The notification centre, its calendar and an application's jump list are all the same
# Windows.UI.Core.CoreWindow class in the same process, and their Win32 titles are not reliable.
# What actually differs is their content: the XAML tree each one exposes through UI Automation.
# This prints that tree so a matcher can be written against something real.
#
#   powershell -ExecutionPolicy Bypass -File tools/uia_tree_probe.ps1 -Hwnd 9176328
#   powershell -ExecutionPolicy Bypass -File tools/uia_tree_probe.ps1 -Hwnd 9176328 -Max 40
param(
    [Parameter(Mandatory = $true)][int64]$Hwnd,
    [int]$Max = 25
)

Add-Type -AssemblyName UIAutomationClient
Add-Type -AssemblyName UIAutomationTypes

$element = [System.Windows.Automation.AutomationElement]::FromHandle([IntPtr]$Hwnd)
if (-not $element) {
    Write-Output 'no automation element for that handle'
    exit 1
}

Write-Output ("root: name='{0}' class='{1}' id='{2}' type='{3}'" -f
    $element.Current.Name, $element.Current.ClassName,
    $element.Current.AutomationId, $element.Current.ControlType.ProgrammaticName)

$all = $element.FindAll([System.Windows.Automation.TreeScope]::Descendants,
                        [System.Windows.Automation.Condition]::TrueCondition)
Write-Output "descendants: $($all.Count)"

$seen = @{}
$printed = 0
for ($i = 0; $i -lt $all.Count; $i++) {
    $e = $all[$i]
    $name = $e.Current.Name
    if ([string]::IsNullOrWhiteSpace($name)) { continue }
    $key = "$name|$($e.Current.AutomationId)"
    if ($seen.ContainsKey($key)) { continue }
    $seen[$key] = $true
    $type = $e.Current.ControlType.ProgrammaticName.Replace('ControlType.', '')
    Write-Output ("{0,-24} id='{1}' name='{2}'" -f $type, $e.Current.AutomationId, $name)
    $printed++
    if ($printed -ge $Max) { Write-Output '...'; break }
}
