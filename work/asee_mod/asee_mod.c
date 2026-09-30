#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/uaccess.h>

#define DEVICE_NAME "asee_mod"
#define BUF_LEN 16

static int major;
static int device_open_count = 0;

static char cbuf[BUF_LEN];
static int w_idx = 0;   /* prochaine position d'écriture */
static int r_idx = 0;   /* prochaine position de lecture */
static int count = 0;   /* nombre d'octets valides non encore lus */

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

        r_idx = (r_idx + 1) % BUF_LEN;
        count--;
        bytes_read++;
    }

    return bytes_read;
}

static ssize_t device_write(struct file *filp, const char *buffer, size_t len, loff_t *offset)
{
    size_t i, n = len;
    char c;

    /* echo ajoute un '\n' final : on ne le stocke pas s'il est présent */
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
        w_idx = (w_idx + 1) % BUF_LEN;

        if (count < BUF_LEN)
            count++;
        else
            r_idx = (r_idx + 1) % BUF_LEN;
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
    major = register_chrdev(0, DEVICE_NAME, &fops);
    if (major < 0) {
        pr_alert("Registering char device failed with %d\n", major);
        return major;
    }
    pr_info("asee_mod: registered with major number %d\n", major);
    pr_info("asee_mod: create it with 'mknod /dev/%s c %d 0'\n", DEVICE_NAME, major);
    return 0;
}

static void __exit asee_mod_exit(void)
{
    unregister_chrdev(major, DEVICE_NAME);
    pr_info("asee_mod: unregistered\n");
}

module_init(asee_mod_init);
module_exit(asee_mod_exit);
MODULE_LICENSE("GPL");