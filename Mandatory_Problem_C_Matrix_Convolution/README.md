# Mandatory Problem C: Multi-Threaded Matrix Convolution (Edge Detection)

## 1. Overview
This C++17 parallel image processor applies a 3x3 Sobel edge-detection convolution filter across a `2048 x 2048` grayscale image stored as a flattened 1D `uint8_t` matrix. It partitions rows across `1` to `8` threads with **zero mutexes or locks** and benchmarks execution speedup using `std::chrono::steady_clock`.

## 2. Folder & File Structure
- `edge_detect.cpp` — Multi-threaded C++17 implementation with 3x3 Sobel `Gx`/`Gy` kernels and 1–8 thread benchmark harness.
- `Makefile` — Compiles with `g++ -O3 -std=c++17 -pthread`.
- `Problem_C_Report.pdf` — Technical report covering zero-lock partitioning, cache locality, and Amdahl's Law.

## 3. How the Code Works (Step-by-Step)
1. **Synthetic Grayscale Image:** Allocates flattened 1D input and output vectors of `2048 * 2048` pixels with sharp rectangular intensity steps (`30`, `220`, `60`) to produce clear verifiable edges.
2. **Dynamic Horizontal Row Partitioning:** Skips the 1-pixel outer border (`row 0`, `row H-1`, `col 0`, `col W-1`) to prevent out-of-bounds kernel indexing. Splits `H - 2` interior rows across `T` threads (`base = (H - 2) / T`), assigning remainder `(H - 2) % T` to the final thread.
3. **Zero-Lock Sobel Convolution (`convolve_strip`):** Each thread reads from the `const` input matrix, multiplies the 3x3 neighborhood by `GX` and `GY`, computes Euclidean magnitude $G = \text{round}(\sqrt{G_x^2 + G_y^2})$, clamps to `[0, 255]` via `std::clamp`, and writes exclusively to its own disjoint output rows.
4. **Benchmarking & Verification:** Measures elapsed time for `T = 1..8` threads with `steady_clock`, prints speedup (`T1 / Tn`), and verifies flat interior pixel `(500,500) == 0` and edge pixel `(500,400) == 255`.

## 4. Core OS Theory & Viva Highlights
- **Why Zero Locks are 100% Safe:** Input is strictly read-only, and every thread writes to non-overlapping output rows—so write-write data races are impossible.
- **Why Separate Output Matrix?** In-place updates overwrite original neighbor pixels before adjacent pixels or threads read them, causing wrong results and race conditions.
- **Row-Wise vs. Column-Wise Cache Locality:** C++ uses row-major memory layout. Row-wise strips stream sequentially through 64-byte cache lines (high cache hits), whereas column-wise striding causes constant cache misses.
- **False Sharing:** Occurs when two threads write to different bytes sharing the same 64-byte cache line—possible only at the boundary between adjacent strips.
- **Why Clamp to `[0, 255]`?** Prevents modulo-256 unsigned wrap-around when casting negative or `> 255` gradients to `uint8_t`.
- **Amdahl's Law & `steady_clock`:** Speedup plateaus beyond physical core counts due to serial overhead and oversubscription; `steady_clock` is strictly monotonic and immune to wall-clock jumps.

## 5. How to Build & Run (Ubuntu Linux)
```bash
cd Mandatory_Problem_C_Matrix_Convolution
make
./edge_detect
```
- **Expected Output:** 1–8 thread speedup table and `Interior flat pixel (500,500): 0 | Edge pixel (500,400): 255`.