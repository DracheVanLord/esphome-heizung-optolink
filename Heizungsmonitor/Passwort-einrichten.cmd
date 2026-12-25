@echo off
setlocal
cd /d "%~dp0"
set "PYTHONPATH=%~dp0..\.build-tools;%~dp0..\..\.build-tools;%LOCALAPPDATA%\ESP32-Starter\python-libs;%PYTHONPATH%"
python tools\admin_usb.py
if errorlevel 1 pause
