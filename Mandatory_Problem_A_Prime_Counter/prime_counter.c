#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/select.h>

#define BATCH_SIZE 500
#define SENTINEL_START -1
#define SENTINEL_END -1

typedef struct {
    int start;
    int end;
} Task;

bool is_prime(int n) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (int i = 3; (long long)i * i <= n; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

void worker_loop(int read_fd, int write_fd) {
    Task task;
    while (read(read_fd, &task, sizeof(Task)) == sizeof(Task)) {
        if (task.start == SENTINEL_START && task.end == SENTINEL_END) {
            break;
        }
        if (task.start < 0 || task.start > task.end) {
            long long error_code = -1;
            write(write_fd, &error_code, sizeof(long long));
            continue;
        }
        long long count = 0;
        for (int num = task.start; num <= task.end; num++) {
            if (is_prime(num)) {
                count++;
            }
        }
        write(write_fd, &count, sizeof(long long));
    }
    close(read_fd);
    close(write_fd);
    exit(0);
}

int main() {
    int N, W, test_error;
    printf("Enter upper bound N (e.g., 100000): ");
    if (scanf("%d", &N) != 1 || N < 1) {
        fprintf(stderr, "Invalid N.\n");
        return 1;
    }
    printf("Enter number of worker processes W (e.g., 4): ");
    if (scanf("%d", &W) != 1 || W < 1 || W > 64) {
        fprintf(stderr, "Invalid W (choose 1 to 64).\n");
        return 1;
    }
    printf("Test invalid-range error reporting first? (1 = Yes, 0 = No): ");
    if (scanf("%d", &test_error) != 1) test_error = 0;

    int p2c[64][2];
    int c2p[64][2];
    pid_t pids[64];

    for (int i = 0; i < W; i++) {
        if (pipe(p2c[i]) == -1 || pipe(c2p[i]) == -1) {
            perror("pipe failed");
            return 1;
        }
    }

    for (int i = 0; i < W; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork failed");
            return 1;
        } else if (pid == 0) {
            for (int j = 0; j < W; j++) {
                if (j != i) {
                    close(p2c[j][0]);
                    close(c2p[j][1]);
                }
                close(p2c[j][1]);
                close(c2p[j][0]);
            }
            worker_loop(p2c[i][0], c2p[i][1]);
        } else {
            pids[i] = pid;
        }
    }

    for (int i = 0; i < W; i++) {
        close(p2c[i][0]);
        close(c2p[i][1]);
    }

    if (test_error == 1) {
        Task bad_task = {500, 100};
        long long resp = 0;
        write(p2c[0][1], &bad_task, sizeof(Task));
        read(c2p[0][0], &resp, sizeof(long long));
        if (resp == -1) {
            printf("[ERROR FLAGGED] Worker 0 rejected invalid range [%d, %d] and returned -1.\n",
                   bad_task.start, bad_task.end);
        }
    }

    int next_num = 1;
    int busy[64] = {0};
    int batches_done[64] = {0};
    int active_workers = 0;
    long long total_primes = 0;

    for (int i = 0; i < W; i++) {
        if (next_num <= N) {
            Task t;
            t.start = next_num;
            t.end = (next_num + BATCH_SIZE - 1 <= N) ? (next_num + BATCH_SIZE - 1) : N;
            next_num = t.end + 1;
            write(p2c[i][1], &t, sizeof(Task));
            busy[i] = 1;
            active_workers++;
        } else {
            Task sentinel = {SENTINEL_START, SENTINEL_END};
            write(p2c[i][1], &sentinel, sizeof(Task));
        }
    }

    while (active_workers > 0) {
        fd_set read_fds;
        FD_ZERO(&read_fds);
        int max_fd = -1;

        for (int i = 0; i < W; i++) {
            if (busy[i]) {
                FD_SET(c2p[i][0], &read_fds);
                if (c2p[i][0] > max_fd) max_fd = c2p[i][0];
            }
        }

        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) < 0) {
            perror("select failed");
            break;
        }

        for (int i = 0; i < W; i++) {
            if (busy[i] && FD_ISSET(c2p[i][0], &read_fds)) {
                long long partial = 0;
                if (read(c2p[i][0], &partial, sizeof(long long)) == sizeof(long long)) {
                    if (partial == -1) {
                        fprintf(stderr, "[ERROR] Worker %d reported an invalid range!\n", i);
                    } else {
                        total_primes += partial;
                        batches_done[i]++;
                    }
                }

                if (next_num <= N) {
                    Task t;
                    t.start = next_num;
                    t.end = (next_num + BATCH_SIZE - 1 <= N) ? (next_num + BATCH_SIZE - 1) : N;
                    next_num = t.end + 1;
                    write(p2c[i][1], &t, sizeof(Task));
                } else {
                    Task sentinel = {SENTINEL_START, SENTINEL_END};
                    write(p2c[i][1], &sentinel, sizeof(Task));
                    busy[i] = 0;
                    active_workers--;
                }
            }
        }
    }

    for (int i = 0; i < W; i++) {
        close(p2c[i][1]);
        close(c2p[i][0]);
        waitpid(pids[i], NULL, 0);
    }

    printf("\n=== Parallel Prime Counter Summary ===\n");
    printf("Range: [1, %d] | Workers: %d | Batch Size: %d\n", N, W, BATCH_SIZE);
    for (int i = 0; i < W; i++) {
        printf("  Worker %d (PID %d) completed %d batches\n", i, pids[i], batches_done[i]);
    }
    printf("Total Prime Numbers Found: %lld\n", total_primes);
    return 0;
}