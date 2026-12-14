@echo off
set "DRIVER_PATH=%~dp0proc_watch.sys"

if not exist "%DRIVER_PATH%" (
    echo [ERROR] proc_watch.sys not found in this folder: %DRIVER_PATH%
    echo Build proc_watch.c with Visual Studio + WDK first, then copy proc_watch.sys here.
    pause
    exit /b 1
)

echo Registering and starting procWatch kernel driver...
sc create procWatch binPath= "%DRIVER_PATH%" type= kernel
sc start procWatch
echo.
echo Driver is active! Open Sysinternals DebugView (Admin) and launch/close Notepad to observe callbacks.
pause