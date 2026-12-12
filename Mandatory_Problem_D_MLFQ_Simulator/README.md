# Mandatory Problem D: Aging-Enabled MLFQ Simulator

## 1. Overview
This Python 3 discrete tick-by-tick CPU scheduler simulates a 3-level Multilevel Feedback Queue (MLFQ) with starvation-preventing aging, generating a complete event log, merged Gantt chart, and per-process performance metrics table.

## 2. Folder & File Structure
- `mlfq_simulator.py` — Complete 3-level MLFQ simulator with aging, Gantt chart, and summary table.
- `Problem_D_Report.pdf` — Technical report with queue rules and verified live run metrics.

## 3. How the Code Works (Step-by-Step)
1. **3 Priority Queues:**
   - **Q1 (High):** Round Robin (`q = 4 ms`). All newly arriving processes enter Q1.
   - **Q2 (Medium):** Round Robin (`q = 8 ms`). Receives processes that exhaust Q1's 4 ms quantum without finishing.
   - **Q3 (Low):** Preemptive Shortest Remaining Time First (SRTF). Receives CPU-bound processes demoted from Q2.
2. **Exact Per-Tick Event Ordering:** At every millisecond `t`:
   - Admit newly arriving processes into Q1.
   - Check waiting ready processes in Q2 and Q3: if `wait_in_queue > 25 ms`, promote upward one level (`Q3 -> Q2` or `Q2 -> Q1`) and reset `wait_in_queue = 0` and `quantum_used = 0`.
   - Preempt the running process if a higher-priority queue becomes non-empty (or a shorter job enters Q3).
   - Dispatch the highest-priority ready process, execute 1 ms, and increment aging wait timers for ready jobs in Q2/Q3.
   - At tick end (`t + 1`), mark completion if `remaining == 0` or demote if the full quantum expired.
3. **Metrics Calculation:** Prints Gantt chart and computes `TAT = CT - AT`, `WT = TAT - BT`, and `RT = FirstStart - AT`.

## 4. Core OS Theory & Viva Highlights
- **Why all new jobs enter Q1?** The scheduler cannot predict burst length beforehand; starting in Q1 gives short interactive jobs fast response times while long jobs naturally demote.
- **What problem does 25 ms Aging solve?** Prevents starvation of low-priority jobs in Q2/Q3 when continuous short arrivals keep Q1 busy.
- **Short Response Time vs. Long Turnaround Time:** A CPU-bound job gets CPU quickly in Q1 (short RT) but demotes to Q3 where higher queues repeatedly preempt it (long TAT).
- **Early Completion in Q2 (e.g., 3 ms of 8 ms):** The process finishes immediately without demotion, and the CPU is dispatched to the next ready process right away.

## 5. How to Run (Windows or Ubuntu)
```powershell
cd Mandatory_Problem_D_MLFQ_Simulator
python mlfq_simulator.py
```
- **Verified Output Averages:** `Avg TAT = 23.43 ms`, `Avg WT = 15.43 ms`, `Avg RT = 0.86 ms`.