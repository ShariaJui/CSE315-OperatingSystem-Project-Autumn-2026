# Mandatory Problem E: Real-Time Task Scheduler (RM / EDF + Polling Server)

## 1. Overview
This Python 3 real-time scheduler compares static-priority **Rate Monotonic (RM)** and dynamic-priority **Earliest Deadline First (EDF)** over one full hyper-period (LCM of periods), complete with schedulability analysis and a periodic **Polling Server (`Ts = 10, Cs = 2`)** for aperiodic jobs.

## 2. Folder & File Structure
- `rt_scheduler.py` — Simulator supporting RM/EDF toggling, Liu & Layland / EDF utilization checks, Polling Server suspension, and deadline-miss logging.
- `Problem_E_Report.pdf` — Technical report and verified task set analysis.

## 3. How the Code Works (Step-by-Step)
1. **Schedulability Analysis:** Includes the Polling Server (`C = 2, T = 10, U = 0.20`) with periodic tasks (`T1`, `T2`, `T3`), computes total utilization $U = \sum(C_i / T_i) = 0.85$, checks RM bound $n(2^{1/n}-1)$ and EDF bound ($U \le 1.0$), and calculates hyper-period via `LCM(8, 20, 40, 10) = 40 ms`.
2. **Tick-by-Tick Simulation (`0` to `hyper_period`):**
   - **Deadline Miss Detection:** If `t >= job.deadline` and `job.remaining > 0`, logs `*** DEADLINE MISS ***`.
   - **Releases:** Releases new periodic instances and replenishes Polling Server budget at multiples of `T`.
   - **Priority Selection:** RM sorts by smallest period `T`; EDF sorts by earliest absolute deadline `release + D`.
   - **Polling Server Empty-Queue Rule:** If the Polling Server is dispatched when the aperiodic queue is empty, it immediately logs `SERVER SUSPEND` and discards its remaining budget until its next period.
   - **Logging:** Logs every context switch, server service tick, and aperiodic job completion with exact timestamps.

## 4. Core OS Theory & Viva Highlights
- **RM vs. EDF Priorities:** RM uses static priorities based on shortest period; EDF uses dynamic priorities based on earliest absolute deadline.
- **Liu & Layland Bound:** A *sufficient* condition for RM. When $U$ is between the RM bound and `1.0`, the bound is inconclusive and exact simulation verifies schedulability.
- **Why EDF reaches 100% while RM caps near 69.3%?** EDF dynamically adapts to deadlines (optimal for implicit-deadline sets up to $U \le 1.0$), whereas RM's fixed priorities can waste slack.
- **Polling Server vs. Background Server:** Polling Server executes at periodic priority (better aperiodic response) while capping its CPU share to $C_s / T_s = 20\%$. An aperiodic job arriving 1 ms after an empty budget suspension must wait until the next server period.

## 5. How to Run (Windows or Ubuntu)
```powershell
cd Mandatory_Problem_E_Realtime_Scheduler
python rt_scheduler.py
```
- **Expected Output:** Full RM and EDF schedulability tables, timestamped event logs, Polling Server suspend/service logs, and `Total Deadline Misses: 0`.