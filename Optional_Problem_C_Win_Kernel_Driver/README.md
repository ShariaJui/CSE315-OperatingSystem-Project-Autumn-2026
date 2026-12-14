# Optional Problem C: Windows Kernel-Mode Process Creation Watcher Driver (WDK) [Bonus]

## 1. Overview
This Windows Kernel-Mode Driver (`proc_watch.sys`) executes in Ring 0 and uses `PsSetCreateProcessNotifyRoutine()` to intercept real-time process creation and termination events across Windows, logging Parent PID and Child PID to Sysinternals DebugView via `DbgPrintEx()`.

## 2. Folder & File Structure
- `proc_watch.c` — WDM kernel driver source code (`DriverEntry`, `ProcessCallback`, `DriverUnload`).
- `register_driver.bat` — Registers (`sc create ... type= kernel`) and starts the `procWatch` kernel service.
- `unload_driver.bat` — Cleanly stops (`sc stop`) and deletes (`sc delete`) the service.
- `Optional_Problem_C_Report.pdf` — Technical report explaining KMCS, Ring 0 callbacks, IRQL, and BSOD prevention.

## 3. Critical Safety Warning
- **Always test inside a Windows Virtual Machine with a clean snapshot.**
- `DriverUnload()` MUST call `PsSetCreateProcessNotifyRoutine(ProcessCallback, TRUE)` before unloading; otherwise Windows immediately crashes with a `SYSTEM_THREAD_EXCEPTION_NOT_HANDLED` BSOD on the next process event.

## 4. Build & Run Steps (Inside a Windows VM with Snapshot)
1. **Build with Visual Studio + WDK:** Create an **Empty WDM Driver** (x64) project in Visual Studio, add `proc_watch.c`, build to generate `proc_watch.sys`, and place `proc_watch.sys` in this folder.
2. **Disable Driver Signature Enforcement (F7):** Hold **Shift + Restart** -> **Troubleshoot** -> **Advanced Options** -> **Startup Settings** -> **Restart** -> Press **F7**.
3. **Open Sysinternals DebugView as Administrator:** Enable **Capture -> Capture Kernel** and **Capture -> Enable Verbose Kernel Output**.
4. **Register & Observe (Admin Command Prompt):**
   ```bat
   register_driver.bat
   ```
   Open and close **Notepad** or **Calculator** to see `[proc_watch] PROCESS CREATED` and `PROCESS EXITED` logs in DebugView.
5. **Unload Cleanly:**
   ```bat
   unload_driver.bat
   ```