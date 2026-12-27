@echo off
setlocal
powershell.exe -NoLogo -NoProfile -File "%~dp0tools\Run.ps1" -Action Starter
set "status=%errorlevel%"
if not "%status%"=="0" pause
exit /b %status%
