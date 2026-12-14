# Optional Problem D: Hybrid Heterogeneous Cluster Computing (MPI + OpenMP) [Bonus]

## 1. Overview
This High-Performance Computing (HPC) solver simulates a **2D Heat Diffusion Stencil (Jacobi Iteration)** on a `4096 x 4096` grid over `500` steps using **Hybrid MPI + OpenMP**. It compares **Symmetric (50/50)** vs. **Asymmetric (70/30)** row partitioning across Performance cores (P-cores, Rank 0) and Efficiency cores (E-cores, Rank 1) to eliminate synchronization stragglers.

## 2. Folder & File Structure
- `hybrid_heat_hpc.c` — Hybrid MPI + OpenMP Jacobi solver using `MPI_THREAD_FUNNELED`, `MPI_Sendrecv()`, ghost halo rows, and O(1) pointer swaps.
- `Makefile` — Compiles with `mpicc -O3 -fopenmp`.
- `hostfile` — OpenMPI host configuration (`localhost slots=2`).
- `run_symmetric.sh` — Launches the 50/50 symmetric benchmark (auto-detects hybrid CPU sets or VM cores).
- `run_asymmetric.sh` — Launches the 70/30 asymmetric benchmark.
- `Optional_Problem_D_Report.pdf` — Technical report with P-core vs. E-core architecture and benchmark analysis.

## 3. Core OS & HPC Theory Highlights
- **`MPI_THREAD_FUNNELED`:** OpenMP spawns worker threads for stencil math, while only the main thread invokes MPI calls—preventing internal MPI lock overhead.
- **`MPI_Sendrecv()` Deadlock Prevention:** Combines blocking send and receive safely so Rank 0 and Rank 1 cannot enter a circular send deadlock when exchanging halo rows.
- **Ghost (Halo) Rows:** Allocating `(local_rows + 2) * N` stores top and bottom neighbor boundary rows (`row 0` and `row local_rows+1`).
- **O(1) Pointer Swap:** Swapping `curr` and `next` avoids copying ~128 MB per step via `memcpy()`.
- **Topology Discovery:** Use `lscpu -e` or `hwloc-ls` to inspect P-cores (higher `MAXMHZ`, SMT) vs. E-cores (lower `MAXMHZ`, single-threaded), and `htop` / `taskset -cp <PID>` for live affinity verification.

## 4. How to Build & Run (Ubuntu Linux)
```bash
cd Optional_Problem_D_Hybrid_HPC
make clean && make
chmod +x run_symmetric.sh run_asymmetric.sh
./run_symmetric.sh
./run_asymmetric.sh
```