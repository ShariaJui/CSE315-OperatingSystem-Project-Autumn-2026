import math
from collections import deque
from functools import reduce


class PeriodicTask:
    def __init__(self, name, execution_time, period, is_server=False):
        self.name = name
        self.C = execution_time
        self.T = period
        self.D = period
        self.is_server = is_server


class Job:
    def __init__(self, task, release_time, job_num):
        self.task = task
        self.name = f"{task.name}_J{job_num}"
        self.release = release_time
        self.deadline = release_time + task.D
        self.remaining = task.C
        self.is_server = task.is_server


class AperiodicJob:
    def __init__(self, name, arrival, burst):
        self.name = name
        self.arrival = arrival
        self.remaining = burst


def lcm_two(a, b):
    return abs(a * b) // math.gcd(a, b)


def compute_lcm(numbers):
    return reduce(lcm_two, numbers)


def schedulability_test(tasks, mode):
    n = len(tasks)
    utilization = sum(t.C / t.T for t in tasks)
    rm_bound = n * (2 ** (1 / n) - 1)

    print(f"\n=== Schedulability Analysis ({mode}) ===")
    for t in tasks:
        tag = " [Polling Server]" if t.is_server else ""
        print(f"  {t.name:<8}: C={t.C}, T={t.T}, U={t.C/t.T:.4f}{tag}")
    print(f"Total CPU Utilization U = {utilization:.4f}")

    if mode == "RM":
        print(f"Liu & Layland RM Bound (n={n}) = {rm_bound:.4f}")
        if utilization <= rm_bound:
            print("Result: GUARANTEED Schedulable under RM (U <= bound).")
        elif utilization <= 1.0:
            print("Result: INCONCLUSIVE by LL bound; simulating exact schedule.")
        else:
            print("Result: UNSCHEDULABLE (U > 1.0); deadline misses expected.")
    else:
        print("EDF Bound = 1.0000")
        if utilization <= 1.0:
            print("Result: GUARANTEED Schedulable under EDF (U <= 1.0).")
        else:
            print("Result: UNSCHEDULABLE under EDF (U > 1.0); deadline misses expected.")


def run_simulation(periodic_tasks, aperiodic_list, mode="RM", use_polling_server=True):
    tasks = list(periodic_tasks)
    if use_polling_server:
        tasks.append(PeriodicTask("PS", execution_time=2, period=10, is_server=True))

    schedulability_test(tasks, mode)
    hyper_period = compute_lcm([t.T for t in tasks])
    print(f"Hyper-Period (LCM) = {hyper_period} ms\n")
    print(f"=== {mode} Execution Log (0 to {hyper_period} ms) ===")

    ready_jobs = []
    aperiodic_queue = deque()
    ap_sorted = sorted([AperiodicJob(a[0], a[1], a[2]) for a in aperiodic_list], key=lambda x: x.arrival)
    ap_idx = 0
    job_counts = {t.name: 0 for t in tasks}

    last_running = "IDLE"
    deadline_misses = 0

    for t in range(hyper_period):
        for job in list(ready_jobs):
            if t >= job.deadline and job.remaining > 0:
                if not job.is_server:
                    print(f"[t={t:3d}] *** DEADLINE MISS *** {job.name} (Deadline={job.deadline}, Rem={job.remaining})")
                    deadline_misses += 1
                ready_jobs.remove(job)

        for task in tasks:
            if t % task.T == 0:
                job_counts[task.name] += 1
                ready_jobs.append(Job(task, t, job_counts[task.name]))
                if task.is_server:
                    print(f"[t={t:3d}] SERVER RELEASE: Polling Server replenished (Cs={task.C})")

        while ap_idx < len(ap_sorted) and ap_sorted[ap_idx].arrival == t:
            ap = ap_sorted[ap_idx]
            aperiodic_queue.append(ap)
            print(f"[t={t:3d}] APERIODIC ARRIVAL: {ap.name} (Burst={ap.remaining})")
            ap_idx += 1

        chosen = None
        while ready_jobs:
            if mode == "RM":
                ready_jobs.sort(key=lambda j: (j.task.T, j.release, j.task.name))
            else:
                ready_jobs.sort(key=lambda j: (j.deadline, j.release, j.task.name))

            candidate = ready_jobs[0]
            if candidate.is_server and len(aperiodic_queue) == 0:
                print(f"[t={t:3d}] SERVER SUSPEND: Polling Server dispatched with empty queue -> budget suspended")
                ready_jobs.pop(0)
                continue
            chosen = candidate
            break

        if chosen is None:
            current_label = "IDLE"
        elif chosen.is_server:
            ap_job = aperiodic_queue[0]
            current_label = f"PS({ap_job.name})"
        else:
            current_label = chosen.name

        if current_label != last_running:
            print(f"[t={t:3d}] CONTEXT SWITCH: {last_running} -> {current_label}")
            last_running = current_label

        if chosen is not None:
            chosen.remaining -= 1
            if chosen.is_server:
                ap_job = aperiodic_queue[0]
                ap_job.remaining -= 1
                print(f"[t={t:3d}] SERVER SERVICE: Serving {ap_job.name} (AP Rem={ap_job.remaining}, PS Budget={chosen.remaining})")
                if ap_job.remaining == 0:
                    print(f"[t={t+1:3d}] APERIODIC COMPLETE: {ap_job.name}")
                    aperiodic_queue.popleft()
            if chosen.remaining == 0:
                ready_jobs.remove(chosen)

    for job in ready_jobs:
        if hyper_period >= job.deadline and job.remaining > 0 and not job.is_server:
            print(f"[t={hyper_period:3d}] *** DEADLINE MISS *** {job.name}")
            deadline_misses += 1

    print(f"\n=== Summary ({mode}) === Total Deadline Misses: {deadline_misses}\n")


if __name__ == "__main__":
    periodic_set = [
        PeriodicTask("T1", execution_time=2, period=8),
        PeriodicTask("T2", execution_time=4, period=20),
        PeriodicTask("T3", execution_time=8, period=40),
    ]
    aperiodic_jobs = [
        ("AP1", 1, 2),
        ("AP2", 19, 3),
    ]

    run_simulation(periodic_set, aperiodic_jobs, mode="RM", use_polling_server=True)
    run_simulation(periodic_set, aperiodic_jobs, mode="EDF", use_polling_server=True)