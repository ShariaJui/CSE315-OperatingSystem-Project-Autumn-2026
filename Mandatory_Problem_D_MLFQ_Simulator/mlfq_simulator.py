from collections import deque

Q1_QUANTUM = 4
Q2_QUANTUM = 8
AGING_THRESHOLD = 25


class Process:
    def __init__(self, pid, arrival, burst):
        self.pid = pid
        self.arrival = arrival
        self.burst = burst
        self.remaining = burst
        self.queue = 1
        self.quantum_used = 0
        self.wait_in_queue = 0
        self.first_start = None
        self.completion = None


def simulate_mlfq(processes):
    procs = [Process(p[0], p[1], p[2]) for p in processes]
    procs.sort(key=lambda p: (p.arrival, p.pid))

    q1 = deque()
    q2 = deque()
    q3 = []

    time = 0
    completed = []
    gantt = []
    running = None
    next_idx = 0
    n = len(procs)

    print("=== Aging-Enabled 3-Level MLFQ Event Log ===")

    while len(completed) < n:
        while next_idx < n and procs[next_idx].arrival == time:
            p = procs[next_idx]
            p.queue = 1
            p.quantum_used = 0
            p.wait_in_queue = 0
            q1.append(p)
            print(f"[t={time:3d} ms] {p.pid} arrived -> enters Q1")
            next_idx += 1

        promoted_q2 = []
        for p in list(q2):
            if p.wait_in_queue > AGING_THRESHOLD:
                q2.remove(p)
                p.queue = 1
                p.wait_in_queue = 0
                p.quantum_used = 0
                promoted_q2.append(p)
        for p in promoted_q2:
            q1.append(p)
            print(f"[t={time:3d} ms] AGING: {p.pid} promoted Q2 -> Q1")

        promoted_q3 = []
        for p in list(q3):
            if p.wait_in_queue > AGING_THRESHOLD:
                q3.remove(p)
                p.queue = 2
                p.wait_in_queue = 0
                p.quantum_used = 0
                promoted_q3.append(p)
        for p in promoted_q3:
            q2.append(p)
            print(f"[t={time:3d} ms] AGING: {p.pid} promoted Q3 -> Q2")

        if running is not None:
            higher_ready = (running.queue > 1 and len(q1) > 0) or (running.queue > 2 and len(q2) > 0)
            shorter_in_q3 = (running.queue == 3 and len(q3) > 0 and
                             min(q3, key=lambda x: (x.remaining, x.arrival)).remaining < running.remaining)

            if higher_ready or shorter_in_q3:
                print(f"[t={time:3d} ms] PREEMPT: {running.pid} (Q{running.queue}) preempted")
                running.wait_in_queue = 0
                if running.queue == 2:
                    q2.appendleft(running)
                elif running.queue == 3:
                    q3.append(running)
                running = None

        if running is None:
            if q1:
                running = q1.popleft()
            elif q2:
                running = q2.popleft()
            elif q3:
                q3.sort(key=lambda x: (x.remaining, x.arrival, x.pid))
                running = q3.pop(0)

            if running is not None:
                running.wait_in_queue = 0
                if running.first_start is None:
                    running.first_start = time

        if running is not None:
            gantt.append((time, f"{running.pid}(Q{running.queue})"))
            running.remaining -= 1
            running.quantum_used += 1
        else:
            gantt.append((time, "IDLE"))

        for p in q2:
            p.wait_in_queue += 1
        for p in q3:
            p.wait_in_queue += 1

        time += 1

        if running is not None:
            if running.remaining == 0:
                running.completion = time
                completed.append(running)
                print(f"[t={time:3d} ms] COMPLETE: {running.pid} finished")
                running = None
            elif running.queue == 1 and running.quantum_used == Q1_QUANTUM:
                running.queue = 2
                running.quantum_used = 0
                running.wait_in_queue = 0
                q2.append(running)
                print(f"[t={time:3d} ms] DEMOTE: {running.pid} Q1 -> Q2 (q=4 exhausted)")
                running = None
            elif running.queue == 2 and running.quantum_used == Q2_QUANTUM:
                running.queue = 3
                running.quantum_used = 0
                running.wait_in_queue = 0
                q3.append(running)
                print(f"[t={time:3d} ms] DEMOTE: {running.pid} Q2 -> Q3 (q=8 exhausted)")
                running = None

    print_results(completed, gantt)


def print_results(completed, gantt):
    merged = []
    for t, label in gantt:
        if merged and merged[-1][2] == label:
            merged[-1][1] = t + 1
        else:
            merged.append([t, t + 1, label])

    print("\n=== Gantt Chart ===")
    for start, end, label in merged:
        print(f"| {label} [{start}-{end}] ", end="")
    print("|\n")

    completed.sort(key=lambda p: p.pid)
    print("=== Process Summary Table ===")
    print(f"{'PID':<6}{'AT':<6}{'BT':<6}{'CT':<6}{'TAT':<6}{'WT':<6}{'RT':<6}")
    print("-" * 42)
    tot_tat = tot_wt = tot_rt = 0
    for p in completed:
        tat = p.completion - p.arrival
        wt = tat - p.burst
        rt = p.first_start - p.arrival
        tot_tat += tat
        tot_wt += wt
        tot_rt += rt
        print(f"{p.pid:<6}{p.arrival:<6}{p.burst:<6}{p.completion:<6}{tat:<6}{wt:<6}{rt:<6}")

    n = len(completed)
    print("-" * 42)
    print(f"Average Turnaround Time : {tot_tat / n:.2f} ms")
    print(f"Average Waiting Time    : {tot_wt / n:.2f} ms")
    print(f"Average Response Time   : {tot_rt / n:.2f} ms")


if __name__ == "__main__":
    sample_processes = [
        ("P1", 0, 20),
        ("P2", 2, 6),
        ("P3", 5, 3),
        ("P4", 10, 14),
        ("P5", 18, 4),
        ("P6", 24, 5),
        ("P7", 30, 4),
    ]
    simulate_mlfq(sample_processes)