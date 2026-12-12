# Mandatory Problem A: Parallel Prime Number Counter

## 1. Overview
This program counts all prime numbers in the range `[1, N]` using `W` forked child worker processes on Linux. Instead of static equal-range splitting (which causes severe load imbalance), the parent acts as a **Dynamic Master-Worker Load Balancer** that sends 500-integer batches over POSIX pipes to whichever worker finishes first.

## 2. Folder & File Structure
- `prime_counter.c` — Complete C source code implementing `fork()`, POSIX pipes, `select()`, sentinel shutdown, error reporting, and `waitpid()`.
- `Makefile` — Compiles the program cleanly with `gcc -O2 -Wall`.
- `Problem_A_Report.pdf` — Technical report and verification summary.

## 3. How the Code Works (Step-by-Step)
1. **Pipe Creation (`2 * W` pipes):** Before calling `fork()`, the parent creates two unidirectional pipes per worker: `p2c[i]` (Parent -> Child tasks) and `c2p[i]` (Child -> Parent prime counts).
2. **Forking & FD Hygiene:** The parent forks `W` children. Immediately after `fork()`, each child closes all unused pipe ends (including sibling pipes) and enters `worker_loop()`, while the parent closes `p2c[i][0]` and `c2p[i][1]`.
3. **Invalid Range Error Check:** If `test_error == 1`, the parent sends an invalid range `{500, 100}` to Worker 0. The child validates `start < 0 || start > end`, returns `-1`, and the parent flags the error.
4. **Dynamic Load Balancing (`select()`):** The parent dispatches the first 500-integer batch to each worker, then loops using `select()` to watch all active `c2p` pipes simultaneously. As soon as any worker finishes, `FD_ISSET()` detects it and feeds it the next 500 numbers until `N` is exhausted.
5. **Sentinel Shutdown & Reaping:** Once all numbers are assigned, the parent sends the shutdown sentinel `{-1, -1}`. Workers detect exact `start == -1 && end == -1`, break out of the loop, and call `exit(0)`. Finally, the parent calls `waitpid()` on every child to prevent zombie processes.

## 4. Core OS Theory & Viva Highlights
- **Why `2 * W` pipes?** Standard POSIX pipes are unidirectional, so each worker needs one pipe for receiving tasks and one for returning results. Dedicated per-child pipes also prevent race conditions.
- **Why close unused file descriptors?** Prevents FD leaks and ensures `read()` detects End-of-File (EOF) when all write ends close.
- **Why Dynamic Batching instead of Static Partitioning?** Testing large numbers for primality takes $O(\sqrt{n})$ trial divisions, much slower than small numbers. Dynamic 500-number batches keep all workers evenly busy.
- **Sentinel vs. Invalid Range:** Workers check `start == -1 && end == -1` FIRST for clean shutdown; any other `start < 0` or `start > end` returns `-1` as an error.
- **Zombie Prevention:** Terminated children stay in the process table as zombies until the parent reaps them with `waitpid()`.

## 5. How to Build & Run (Ubuntu Linux)
```bash
cd Mandatory_Problem_A_Prime_Counter
make
./prime_counter
```
- **Sample Inputs:** `N = 100000`, `W = 4`, `test_error = 1`
- **Expected Output:** `[ERROR FLAGGED]` for `[500, 100]` and `Total Prime Numbers Found: 9592`.