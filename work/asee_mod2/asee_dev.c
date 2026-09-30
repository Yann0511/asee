#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/uaccess.h>
#include <linux/slab.h>
#include "asee_mod.h"

static int major;
static int device_open_count = 0;

char *cbuf = NULL;
int buf_size = ASEE_BUF_DEFAULT_SIZE;
int w_idx = 0;
int r_idx = 0;
int count = 0;

static int device_open(struct inode *inode, struct file *file)
{
    if (device_open_count)
        return -EBUSY;
    device_open_count++;
    try_module_get(THIS_MODULE);
    return 0;
}

static int device_release(struct inode *inode, struct file *file)
{
    device_open_count--;
    module_put(THIS_MODULE);
    return 0;
}

static ssize_t device_read(struct file *filp, char *buffer, size_t len, loff_t *offset)
{
    size_t bytes_read = 0;

    while (bytes_read < len && count > 0) {
        if (put_user(cbuf[r_idx], buffer + bytes_read))
            return -EFAULT;

        r_idx = (r_idx + 1) % buf_size;
        count--;
        bytes_read++;
    }

    return bytes_read;
}

static ssize_t device_write(struct file *filp, const char *buffer, size_t len, loff_t *offset)
{
    size_t i, n = len;
    char c;

    if (n > 0) {
        char last;
        if (get_user(last, buffer + n - 1))
            return -EFAULT;
        if (last == '\n')
            n--;
    }

    for (i = 0; i < n; i++) {
        if (get_user(c, buffer + i))
            return -EFAULT;

        cbuf[w_idx] = c;
        w_idx = (w_idx + 1) % buf_size;

        if (count < buf_size)
            count++;
        else
            r_idx = (r_idx + 1) % buf_size;
    }

    return len;
}

static struct file_operations fops = {
    .read = device_read,
    .write = device_write,
    .open = device_open,
    .release = device_release,
};

static int __init asee_mod_init(void)
{
    cbuf = kmalloc(buf_size, GFP_KERNEL);
    if (!cbuf) {
        pr_alert("asee_mod: kmalloc failed\n");
        return -ENOMEM;
    }

    major = register_chrdev(0, DEVICE_NAME, &fops);
    if (major < 0) {
        pr_alert("Registering char device failed with %d\n", major);
        kfree(cbuf);
        return major;
    }

    if (asee_sysfs_init()) {
        pr_alert("asee_mod: sysfs init failed\n");
        unregister_chrdev(major, DEVICE_NAME);
        kfree(cbuf);
        return -ENOMEM;
    }

    pr_info("asee_mod: registered with major number %d\n", major);
    pr_info("asee_mod: create it with 'mknod /dev/%s c %d 0'\n", DEVICE_NAME, major);
    return 0;
}

static void __exit asee_mod_exit(void)
{
    asee_sysfs_exit();
    unregister_chrdev(major, DEVICE_NAME);
    kfree(cbuf);
    pr_info("asee_mod: unregistered\n");
}

module_init(asee_mod_init);
module_exit(asee_mod_exit);
MODULE_LICENSE("GPL");