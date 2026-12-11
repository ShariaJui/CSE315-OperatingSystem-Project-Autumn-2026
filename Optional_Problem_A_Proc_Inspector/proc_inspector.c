#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/sched/signal.h>
#include <linux/jiffies.h>
#include <linux/rcupdate.h>
#include <linux/mm.h>
#include <linux/version.h>

#define PROC_NAME "os_stats"

static unsigned int get_task_state_compat(struct task_struct *task) {
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 14, 0)
    return READ_ONCE(task->__state);
#else
    return task->state;
#endif
}

static int os_stats_show(struct seq_file *m, void *v) {
    struct task_struct *task;
    int total_count = 0;
    int running_count = 0;
    int sleeping_count = 0;
    unsigned long total_vm_pages = 0;

    rcu_read_lock();
    for_each_process(task) {
        total_count++;
        if (get_task_state_compat(task) == TASK_RUNNING) {
            running_count++;
        } else {
            sleeping_count++;
        }
        if (task->mm != NULL) {
            total_vm_pages += task->mm->total_vm;
        }
    }
    rcu_read_unlock();

    seq_printf(m, "=== CSC413 Kernel Process Inspector ===\n");
    seq_printf(m, "Total Active Processes   : %d\n", total_count);
    seq_printf(m, "Runnable (TASK_RUNNING)  : %d\n", running_count);
    seq_printf(m, "Sleeping / Non-Running   : %d\n", sleeping_count);
    seq_printf(m, "Total User VM Pages      : %lu pages\n", total_vm_pages);
    seq_printf(m, "Current Caller PID       : %d (%s)\n", current->pid, current->comm);
    seq_printf(m, "Kernel Jiffies Uptime    : %lu\n", jiffies);

    printk(KERN_INFO "proc_inspector: /proc/%s queried by PID %d.\n", PROC_NAME, current->pid);
    return 0;
}

static int os_stats_open(struct inode *inode, struct file *file) {
    return single_open(file, os_stats_show, NULL);
}

static const struct proc_ops os_stats_fops = {
    .proc_open    = os_stats_open,
    .proc_read    = seq_read,
    .proc_lseek   = seq_lseek,
    .proc_release = single_release,
};

static int __init proc_inspector_init(void) {
    if (!proc_create(PROC_NAME, 0444, NULL, &os_stats_fops)) {
        return -ENOMEM;
    }
    printk(KERN_INFO "proc_inspector: Loaded module into kernel space.\n");
    return 0;
}

static void __exit proc_inspector_exit(void) {
    remove_proc_entry(PROC_NAME, NULL);
    printk(KERN_INFO "proc_inspector: Unloaded module cleanly.\n");
}

module_init(proc_inspector_init);
module_exit(proc_inspector_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("CSE315 Student");
MODULE_DESCRIPTION("Linux /proc Process Inspector LKM");