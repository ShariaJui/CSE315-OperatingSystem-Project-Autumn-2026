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

### 5. Optional Problem C — Windows Kernel-Mode Process Watcher Driver (Windows VM ONLY!)
- **Prerequisite:** Build `proc_watch.c` with Visual Studio + WDK to produce `proc_watch.sys`, boot the Windows VM with **F7 (Disable Driver Signature Enforcement)**, and open **Sysinternals DebugView (Admin)** with **Capture Kernel** + **Enable Verbose Kernel Output**.
- **Run in Administrator Command Prompt (inside `Optional_Problem_C_Win_Kernel_Driver`):**
```bat
register_driver.bat
```
- Launch and close Notepad/Calculator to observe `PROCESS CREATED` and `PROCESS EXITED` logs in DebugView, then unload cleanly:
```bat
unload_driver.bat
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


### 4. Optional Problem D — Hybrid Heterogeneous Cluster Computing (MPI + OpenMP)
- **One-time install on Ubuntu (if not already installed):**
```bash
sudo apt update && sudo apt install -y openmpi-bin libopenmpi-dev hwloc htop
```
- **Inspect CPU Topology:**
```bash
lscpu -e
```
- **Compile & Run Symmetric (50/50) and Asymmetric (70/30):**
```bash
cd Optional_Problem_D_Hybrid_HPC
make clean && make
chmod +x run_symmetric.sh run_asymmetric.sh
./run_symmetric.sh
./run_asymmetric.sh
cd ..
```
- **Live Core Affinity Demo (Optional 2nd Ubuntu Terminal via `Ctrl + Alt + T`):** Run `htop` while `./run_asymmetric.sh` is running in Terminal 1.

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