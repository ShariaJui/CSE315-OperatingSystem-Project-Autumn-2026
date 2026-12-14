#include <mpi.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 4096
#define STEPS 500
#define TAG_HALO_UP 10
#define TAG_HALO_DOWN 20

int main(int argc, char **argv) {
    int provided = 0;
    MPI_Init_thread(&argc, &argv, MPI_THREAD_FUNNELED, &provided);

    int rank = 0, size = 1;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int asymmetric = (argc > 1 && strcmp(argv[1], "--mode=asymmetric") == 0);
    int split_row = asymmetric ? (int)(N * 0.70) : (N / 2);

    int local_rows;
    if (size == 1) {
        local_rows = N;
    } else if (rank == 0) {
        local_rows = split_row;
    } else {
        local_rows = N - split_row;
    }

    /* Allocate local_rows + 2 ghost (halo) rows: row 0 (top halo) and row local_rows+1 (bottom halo) */
    size_t total_cells = (size_t)(local_rows + 2) * (size_t)N;
    double *curr = (double *)calloc(total_cells, sizeof(double));
    double *next = (double *)calloc(total_cells, sizeof(double));
    if (!curr || !next) {
        fprintf(stderr, "[Rank %d] Memory allocation failed!\n", rank);
        free(curr);
        free(next);
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    /* Initialize a constant heat source along the top boundary of Rank 0 */
    if (rank == 0) {
        for (int j = 0; j < N; j++) {
            curr[(size_t)1 * N + j] = 100.0;
            next[(size_t)1 * N + j] = 100.0;
        }
    }

    MPI_Barrier(MPI_COMM_WORLD);
    double total_wait = 0.0;
    double t0 = MPI_Wtime();

    for (int step = 0; step < STEPS; step++) {
        double w_start = MPI_Wtime();

        /* Direct Point-to-Point Halo Exchange between P-Core Rank 0 and E-Core Rank 1 */
        if (rank == 0 && size > 1) {
            MPI_Sendrecv(&curr[(size_t)local_rows * N], N, MPI_DOUBLE, 1, TAG_HALO_DOWN,
                         &curr[(size_t)(local_rows + 1) * N], N, MPI_DOUBLE, 1, TAG_HALO_UP,
                         MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        } else if (rank == 1) {
            MPI_Sendrecv(&curr[(size_t)1 * N], N, MPI_DOUBLE, 0, TAG_HALO_UP,
                         &curr[0], N, MPI_DOUBLE, 0, TAG_HALO_DOWN,
                         MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }

        total_wait += (MPI_Wtime() - w_start);

        /* OpenMP Shared-Memory 2D Jacobi Stencil Update */
        #pragma omp parallel for collapse(2) schedule(static)
        for (int i = 1; i <= local_rows; i++) {
            for (int j = 1; j < N - 1; j++) {
                next[(size_t)i * N + j] = 0.25 * (
                    curr[(size_t)(i - 1) * N + j] +
                    curr[(size_t)(i + 1) * N + j] +
                    curr[(size_t)i * N + (j - 1)] +
                    curr[(size_t)i * N + (j + 1)]
                );
            }
        }

        /* O(1) Pointer Swap instead of expensive memcpy() */
        double *tmp = curr;
        curr = next;
        next = tmp;
    }

    double elapsed = MPI_Wtime() - t0;
    double max_time = 0.0;
    MPI_Reduce(&elapsed, &max_time, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    printf("[Rank %d | Threads: %d] Mode: %s | Rows: %d (%.1f%%) | Barrier/Halo Wait: %.4f s | Total Time: %.4f s\n",
           rank, omp_get_max_threads(), asymmetric ? "Asymmetric" : "Symmetric",
           local_rows, (local_rows * 100.0) / N, total_wait, elapsed);

    MPI_Barrier(MPI_COMM_WORLD);
    if (rank == 0) {
        printf("=== Cluster Run Complete (%s) | Grid: %dx%d | Steps: %d | Wall Time: %.4f s ===\n",
               asymmetric ? "Asymmetric 70/30 Split" : "Symmetric 50/50 Split",
               N, N, STEPS, max_time);
    }

    free(curr);
    free(next);
    MPI_Finalize();
    return 0;
}