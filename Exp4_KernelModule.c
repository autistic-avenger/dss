#include <linux/init.h>
#include <linux/jiffies.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("OS Lab");
MODULE_DESCRIPTION("A procfs jiffies reader");

static int hello_proc_show(struct seq_file *m, void *v)
{
    seq_printf(m, "Hello from kernel space! Current uptime ticks (jiffies): %lu\n", jiffies);
    return 0;
}

static int hello_proc_open(struct inode *inode, struct file *file)
{
    return single_open(file, hello_proc_show, NULL);
}

static const struct proc_ops hello_proc_ops = {
    .proc_open = hello_proc_open,
    .proc_read = seq_read,
    .proc_lseek = seq_lseek,
    .proc_release = single_release,
};

static int __init hello_init(void)
{
    if (!proc_create("hello_kernel", 0444, NULL, &hello_proc_ops)) return -ENOMEM;
    pr_info("hello_proc: Module loaded successfully.\n");
    return 0;
}

static void __exit hello_exit(void)
{
    remove_proc_entry("hello_kernel", NULL);
    pr_info("hello_proc: Module unloaded.\n");
}

module_init(hello_init);
module_exit(hello_exit);
