@echo off
echo Stopping and removing procWatch kernel driver...
sc stop procWatch
sc delete procWatch
echo.
echo Driver stopped and deleted cleanly.
pause