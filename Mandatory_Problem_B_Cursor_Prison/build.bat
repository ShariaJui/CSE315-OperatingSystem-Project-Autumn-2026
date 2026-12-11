@echo off
gcc -O2 -Wall cursor_prison.c -o cursor_prison.exe -luser32
if %errorlevel% neq 0 (
    echo Build failed! Make sure MinGW-w64 gcc is installed.
    exit /b 1
)
echo Build succeeded! Run: .\cursor_prison.exe Notepad