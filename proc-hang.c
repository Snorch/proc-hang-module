/*
 * Simple kernel module that creates /proc/hang file. Reading from this file
 * causes a 60 second busyloop in kernel context. This is for testing cgroup
 * freezer timeout warning.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/uaccess.h>
#include <linux/sched.h>
#include <linux/jiffies.h>

#define PROC_NAME "hang"
#define HANG_DURATION_SECONDS 60

static struct proc_dir_entry *proc_file;

static ssize_t proc_hang_read(struct file *file, char __user *buf,
			      size_t count, loff_t *ppos)
{
	unsigned long timeout_jiffies = jiffies + HANG_DURATION_SECONDS * HZ;

	/* Busyloop for HANG_DURATION_SECONDS seconds */
	while (time_before(jiffies, timeout_jiffies)) {
		/* Prevent compiler from optimizing away the loop */
		cpu_relax();
		/* Reschedule to prevent softlockup */
		cond_resched();
	}

	return 0;
}

static const struct proc_ops proc_hang_ops = {
	.proc_read = proc_hang_read,
};

static int __init proc_hang_init(void)
{
	proc_file = proc_create(PROC_NAME, 0444, NULL, &proc_hang_ops);
	if (!proc_file) {
		pr_err("proc_hang: Failed to create /proc/%s\n", PROC_NAME);
		return -ENOMEM;
	}

	pr_info("proc_hang: Created /proc/%s\n", PROC_NAME);
	return 0;
}

static void __exit proc_hang_exit(void)
{
	if (proc_file) {
		remove_proc_entry(PROC_NAME, NULL);
		pr_info("proc_hang: Removed /proc/%s\n", PROC_NAME);
	}
}

module_init(proc_hang_init);
module_exit(proc_hang_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Module");
MODULE_DESCRIPTION("Creates /proc/hang file, causing 60 second busyloop in kernel on read.");
