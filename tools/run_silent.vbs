' Run a command with no console window.
'
'   wscript tools\run_silent.vbs "python tools\windhawk_log.py --layout"
'   wscript tools\run_silent.vbs powershell -NoProfile -File tools\deploy_windhawk.ps1
'
' Exits with the command's own exit code, so it can be used from automation. This is
' the house style for tool scripts (AGENTS.md R13): a scheduled task, a hook or an
' agent invoking a helper must not flash a console window on the user's desktop.
Option Explicit

Dim shell, command, index, exitCode

If WScript.Arguments.Count = 0 Then
    WScript.Echo "usage: wscript run_silent.vbs <command> [args...]"
    WScript.Quit 2
End If

Set shell = CreateObject("WScript.Shell")

command = WScript.Arguments(0)
For index = 1 To WScript.Arguments.Count - 1
    command = command & " " & WScript.Arguments(index)
Next

' 0 = hidden window, True = wait for completion so the exit code is meaningful.
exitCode = shell.Run(command, 0, True)
WScript.Quit exitCode
