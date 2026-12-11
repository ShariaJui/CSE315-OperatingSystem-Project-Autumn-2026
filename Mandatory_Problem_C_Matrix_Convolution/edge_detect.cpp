#include <iostream>
#include <vector>
#include <thread>
#include <cmath>
#include <cstdint>
#include <chrono>
#include <algorithm>
#include <iomanip>

const int GX[3][3] = {
    {-1, 0, 1},
    {-2, 0, 2},
    {-1, 0, 1}
};

const int GY[3][3] = {
    {-1, -2, -1},
    { 0,  0,  0},
    { 1,  2,  1}
};

void convolve_strip(const std::vector<uint8_t>& input,
                    std::vector<uint8_t>& output,
                    int H, int W, int start_row, int end_row) {
    for (int y = start_row; y < end_row; ++y) {
        for (int x = 1; x < W - 1; ++x) {
            int sum_x = 0;
            int sum_y = 0;

            for (int ky = -1; ky <= 1; ++ky) {
                int row_offset = (y + ky) * W;
                for (int kx = -1; kx <= 1; ++kx) {
                    int pixel = input[row_offset + (x + kx)];
                    sum_x += pixel * GX[ky + 1][kx + 1];
                    sum_y += pixel * GY[ky + 1][kx + 1];
                }
            }

            int magnitude = static_cast<int>(std::round(std::sqrt(sum_x * sum_x + sum_y * sum_y)));
            magnitude = std::clamp(magnitude, 0, 255);
            output[y * W + x] = static_cast<uint8_t>(magnitude);
        }
    }
}

double run_benchmark(const std::vector<uint8_t>& input,
                     std::vector<uint8_t>& output,
                     int H, int W, int num_threads) {
    int interior_rows = H - 2;
    int active_threads = std::min(num_threads, interior_rows);
    int base_rows = interior_rows / active_threads;
    int remainder = interior_rows % active_threads;

    std::vector<std::thread> threads;
    threads.reserve(active_threads);

    auto t_start = std::chrono::steady_clock::now();

    for (int t = 0; t < active_threads; ++t) {
        int start_row = 1 + t * base_rows;
        int count = base_rows + ((t == active_threads - 1) ? remainder : 0);
        int end_row = start_row + count;

        threads.emplace_back(convolve_strip,
                             std::cref(input), std::ref(output),
                             H, W, start_row, end_row);
    }

    for (auto& th : threads) {
        th.join();
    }

    auto t_end = std::chrono::steady_clock::now();
    std::chrono::duration<double, std::milli> elapsed = t_end - t_start;
    return elapsed.count();
}

int main() {
    const int H = 2048;
    const int W = 2048;

    std::vector<uint8_t> input(H * W, 30);
    std::vector<uint8_t> output(H * W, 0);

    for (int y = 400; y < 1600; ++y) {
        for (int x = 400; x < 1600; ++x) {
            input[y * W + x] = 220;
        }
    }
    for (int y = 700; y < 1300; ++y) {
        for (int x = 700; x < 1300; ++x) {
            input[y * W + x] = 60;
        }
    }

    std::cout << "=== Multi-Threaded 3x3 Sobel Edge Detection Benchmark ===\n";
    std::cout << "Image Size: " << H << " x " << W << " (" << (H * W) << " pixels)\n";
    std::cout << "Hardware Threads Available: " << std::thread::hardware_concurrency() << "\n\n";

    std::cout << std::left << std::setw(12) << "Threads"
              << std::setw(18) << "Time (ms)"
              << std::setw(15) << "Speedup" << "\n";
    std::cout << "---------------------------------------------\n";

    double base_time_ms = 0.0;
    for (int t = 1; t <= 8; ++t) {
        std::fill(output.begin(), output.end(), 0);
        double ms = run_benchmark(input, output, H, W, t);
        if (t == 1) base_time_ms = ms;
        double speedup = base_time_ms / ms;

        std::cout << std::left << std::setw(12) << t
                  << std::setw(18) << std::fixed << std::setprecision(2) << ms
                  << std::setprecision(2) << speedup << "x\n";
    }

    std::cout << "\nVerification -> Interior flat pixel (500,500): "
              << (int)output[500 * W + 500]
              << " | Edge pixel (500,400): "
              << (int)output[500 * W + 400] << "\n";
    return 0;
}