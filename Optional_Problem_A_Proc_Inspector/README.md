# Optional Problem A: Linux Kernel /proc Process Inspector Module [Bonus]

## 1. Overview
This Loadable Linux Kernel Module (LKM) executes inside Ring 0 (kernel space) and exposes live OS process statistics to Ring 3 (user space) via the virtual file `/proc/os_stats` using the `seq_file` interface. It includes the full extension task counting runnable (`TASK_RUNNING`) vs. sleeping processes and summing total allocated user virtual memory pages (`total_vm`).

## 2. Folder & File Structure
- `proc_inspector.c` — Kernel module source implementing `/proc/os_stats`, RCU-safe traversal, process state counts, and user VM page summation.
- `Makefile` — Kbuild Makefile invoking `/lib/modules/$(shell uname -r)/build`.
- `Optional_A_Report.pdf` — Technical report explaining Kernel vs. User Space memory boundaries.

## 3. How the Code Works (Step-by-Step)
1. **Module Load (`proc_inspector_init`):** Calls `proc_create("os_stats", 0444, NULL, &os_stats_fops)` to create a read-only virtual file (`r--r--r--`) and logs load status via `printk(KERN_INFO ...)`.
2. **Safe Process Traversal (`os_stats_show`):** Wraps `for_each_process(task)` inside `rcu_read_lock()` / `rcu_read_unlock()` so concurrently exiting tasks cannot be freed mid-traversal.
3. **Extension 1 (State Count):** Reads task state safely via kernel-compatible `READ_ONCE(task->__state)` to classify `TASK_RUNNING` vs. sleeping tasks.
4. **Extension 2 (Safe VM Accounting):** Explicitly checks `if (task->mm != NULL)` to skip kernel threads before summing `task->mm->total_vm`, preventing a NULL-pointer kernel panic.
5. **Module Unload (`proc_inspector_exit`):** Calls `remove_proc_entry("os_stats", NULL)` and logs clean unload to `dmesg`.

## 4. Core OS Theory & Viva Highlights
- **Ring 0 vs. Ring 3:** Ring 0 has unrestricted hardware/kernel memory access (bugs cause Kernel Panic); Ring 3 is isolated and uses system calls (bugs cause `SIGSEGV` only for that process).
- **Why `seq_file`?** Safely handles pagination and multi-page output (> 4 KB) without buffer overflows.
- **Why `printk()` instead of `printf()`?** Standard `libc` does not exist inside the kernel; `printk()` writes to the kernel ring buffer (`dmesg`).
- **Why `MODULE_LICENSE("GPL")`?** Prevents tainting the kernel and enables access to `EXPORT_SYMBOL_GPL` kernel symbols.

## 5. How to Build & Run (Ubuntu Linux)
```bash
cd Optional_Problem_A_Proc_Inspector
make
sudo insmod proc_inspector.ko
cat /proc/os_stats
sudo rmmod proc_inspector
sudo dmesg | tail -n 5
```