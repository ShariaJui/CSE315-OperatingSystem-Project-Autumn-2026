# Mandatory Problem B: Screen Edge Cursor Prison (Win32 API)

## 1. Overview
This background Windows desktop utility monitors the active foreground window. Whenever the user focuses a target application (such as `Notepad` or `Calculator`), the utility confines the mouse cursor inside a centered bounding box equal to 50% of the primary monitor's width and height, pushes the cursor 10 pixels inward on edge contact, and exits cleanly via a global emergency hotkey (`Ctrl + Shift + Q`).

## 2. Folder & File Structure
- `cursor_prison.c` — Win32 C implementation using `user32` APIs.
- `build.bat` — Windows build script compiling with MinGW-w64 (`-luser32`).
- `Problem_B_Report.pdf` — Technical report covering SDK setup, CPU efficiency, and multi-monitor geometry.

## 3. How the Code Works (Step-by-Step)
1. **Hotkey Registration:** Calls `RegisterHotKey(NULL, 1, MOD_CONTROL | MOD_SHIFT, 'Q')` so `Ctrl + Shift + Q` works globally from any application.
2. **50% Centered Safe Box:** Queries primary monitor width `W = GetSystemMetrics(SM_CXSCREEN)` and height `H = GetSystemMetrics(SM_CYSCREEN)`, then sets `left = W/4`, `right = 3*W/4`, `top = H/4`, `bottom = 3*H/4`.
3. **Foreground Monitoring Loop:** Uses non-blocking `PeekMessage()` to check for `WM_HOTKEY`. Calls `GetForegroundWindow()` and `GetWindowTextA()`, then matches the target app using substring search (`strstr`) so dynamic file titles (e.g., `notes.txt - Notepad`) still match.
4. **Confinement & 10 px Push:** When focused, calls `ClipCursor(&box)` to strictly lock the pointer at the OS level, and checks `GetCursorPos()` to push it 10 pixels inward via `SetCursorPos()` if it touches any edge. When focus leaves the target app, `ClipCursor(NULL)` unlocks it.
5. **CPU Efficiency & Clean Exit:** Calls `Sleep(10)` each iteration to avoid 100% CPU spinning. On `Ctrl + Shift + Q`, jumps to `cleanup:`, executes `ClipCursor(NULL)` and `UnregisterHotKey()`, and exits safely.

## 4. Core OS Theory & Viva Highlights
- **Why link `-luser32`?** All window, cursor, and hotkey APIs live inside Windows `user32.lib` / `user32.dll`.
- **`ClipCursor()` vs. `GetCursorPos/SetCursorPos`:** `ClipCursor()` enforces hard confinement inside Windows' input subsystem so fast mouse flicks cannot escape, while `SetCursorPos()` provides the smooth 10-pixel inward bounce.
- **Why `ClipCursor(NULL)` on exit?** Cursor clipping is system-wide; omitting it leaves the user's mouse trapped after exit.
- **Multi-Monitor (`SM_CXSCREEN` vs. `SM_CXVIRTUALSCREEN`):** `SM_CXSCREEN` measures only the primary display; `SM_CXVIRTUALSCREEN` combines all monitors, placing the 50% box across the bezel between screens.
- **UIPI:** User Interface Privilege Isolation blocks a non-admin utility from controlling the cursor over an elevated Administrator window.

## 5. How to Build & Run (Windows PowerShell)
```powershell
cd Mandatory_Problem_B_Cursor_Prison
.\build.bat
.\cursor_prison.exe Notepad
```
- **Test:** Click inside Notepad to lock cursor. Switch away (`Alt + Tab`) to unlock.
- **Exit:** Press `Ctrl + Shift + Q` to unlock cursor and terminate cleanly.