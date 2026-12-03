@echo off
setlocal
cd /d "%~dp0"
where pythonw >nul 2>nul
if %errorlevel%==0 (
  start "" pythonw "%~dp0cn7c_gui.py"
) else (
  python "%~dp0cn7c_gui.py"
)
endlocal
