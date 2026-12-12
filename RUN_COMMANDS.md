# CSE315 / CSC413 - Quick Run & Git Commands Guide

Use this file to quickly copy and run any problem during practice .
Always start from the main project folder before running a problem.

---

## PART 1: Windows Commands (Run in VS Code PowerShell Terminal)

### 1. Mandatory Problem D — MLFQ Simulator (Same Terminal)
```powershell
cd Mandatory_Problem_D_MLFQ_Simulator
python mlfq_simulator.py
cd ..
```

### 2. Mandatory Problem E — Real-Time RM/EDF Scheduler (Same Terminal)
```powershell
cd Mandatory_Problem_E_Realtime_Scheduler
python rt_scheduler.py
cd ..
```

### 3. Mandatory Problem B — Screen Edge Cursor Prison (Same Terminal)
```powershell
cd Mandatory_Problem_B_Cursor_Prison
.\build.bat
.\cursor_prison.exe Notepad
```
- **Test:** Click inside Notepad to lock the cursor inside the centered 50% box.
- **Exit:** Press `Ctrl + Shift + Q` to unlock cursor and exit cleanly.
- **Return to main folder:**
```powershell
cd ..
```

### 4. Optional Problem B — Distributed Client-Server Monitor (2 Separate Terminals)
**Terminal 1 (Server — keep running):**
```powershell
cd Optional_Problem_B_Distributed_Monitor\src
javac *.java
java TelemetryServer
```
*For demo:*
```powershell
cd Optional_Problem_B_Distributed_Monitor
.\run_server.bat
```

**Terminal 2 (Click `+` in VS Code Terminal to open a separate terminal for Client):**
```powershell
cd Optional_Problem_B_Distributed_Monitor\src
java TelemetryClient
```
*For demo:*
```powershell
cd Optional_Problem_B_Distributed_Monitor
.\run_client.bat
```
- **Stop both:** Press `Ctrl + C` in both terminals.
- **Return to main folder:**
```powershell
cd ..\..
```

---

## PART 2: Ubuntu Linux Commands (Run in VMware Ubuntu Terminal)

### Go to Project Folder First
```bash
cd ~/CSE315-OperatingSystem-Project-Autumn-2026
```

*(If pasting adds weird `^[[200~` symbols in Ubuntu Terminal, run this once: `printf '\e[?2004l'`)*

### 1. Mandatory Problem A — Parallel Prime Counter (Same Terminal)
```bash
cd Mandatory_Problem_A_Prime_Counter
make clean && make
./prime_counter
```
- **Sample Inputs:** `100000` (Enter) -> `4` (Enter) -> `1` (Enter)
- **Expected Output:** `Total Prime Numbers Found: 9592`
- **Return to main folder:**
```bash
cd ..
```

### 2. Mandatory Problem C — Multi-Threaded Matrix Convolution (Same Terminal)
```bash
cd Mandatory_Problem_C_Matrix_Convolution
make clean && make
./edge_detect
cd ..
```
- **Expected Verification:** `Interior flat pixel (500,500): 0 | Edge pixel (500,400): 255`

### 3. Optional Problem A — Linux Kernel `/proc/os_stats` Module (Same Terminal)
```bash
cd Optional_Problem_A_Proc_Inspector
make clean && make
sudo insmod proc_inspector.ko
cat /proc/os_stats
sudo rmmod proc_inspector
sudo dmesg | tail -n 5
cd ..
```
- **Expected Output:** Live process stats (`Total Active Processes`, `TASK_RUNNING`, `Sleeping`, `Total User VM Pages`) and 3 kernel log lines in `dmesg`.

---

## PART 3: GitHub Update Commands (Push & Pull)

### Push Changes to GitHub (After editing or adding any file)
Run these from the **main project folder** (works on both Windows PowerShell and Ubuntu Terminal):
```bash
git add .
git commit -m "Update project files"
git push
```

### Pull Latest Changes from GitHub (To sync the other OS)
Run this from the **main project folder** on Windows or Ubuntu:
```bash
git pull
```

### First-Time Ubuntu Line-Ending Fix (Only if new `.c`, `.cpp`, or `Makefile` was added on Windows)
```bash
dos2unix */Makefile */*.c */*.cpp
```