@echo off
setlocal
cd /d "%~dp0"
python tools\ota_windows.py
if errorlevel 1 pause
