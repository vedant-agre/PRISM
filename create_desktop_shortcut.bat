@echo off
powershell -NoProfile -ExecutionPolicy Bypass -Command "$ws = New-Object -ComObject WScript.Shell; $s = $ws.CreateShortcut([System.IO.Path]::Combine([Environment]::GetFolderPath('Desktop'), 'PRISM.lnk')); $s.TargetPath = '%~dp0PRISM.exe'; $s.WorkingDirectory = '%~dp0'; $s.Description = 'PRISM - Quick Task Opener'; $s.Save()"
echo Desktop shortcut 'PRISM' created on your Desktop!
pause
