#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/slab.h>
#include "asee_mod.h"

static struct kobject *asee_kobj;

static ssize_t asee_buf_size_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
    return sprintf(buf, "%d\n", buf_size);
}

static ssize_t asee_buf_size_store(struct kobject *kobj, struct kobj_attribute *attr,
                                     const char *buf, size_t n)
{
    int new_size, ret, i;
    char *new_buf;

    ret = kstrtoint(buf, 10, &new_size);
    if (ret < 0)
        return ret;

    if (new_size <= 0)
        return -EINVAL;

    if (new_size < count) {
        pr_err("asee_mod: cannot shrink buffer to %d, %d bytes currently stored\n",
               new_size, count);
        return -EINVAL;
    }

    new_buf = kmalloc(new_size, GFP_KERNEL);
    if (!new_buf)
        return -ENOMEM;

    /* Recopie les 'count' octets valides dans l'ordre logique, à partir de l'index 0 */
    for (i = 0; i < count; i++)
        new_buf[i] = cbuf[(r_idx + i) % buf_size];

    kfree(cbuf);
    cbuf = new_buf;
    buf_size = new_size;
    r_idx = 0;
    w_idx = count % buf_size;

    return n;
}

static ssize_t asee_buf_count_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
    return sprintf(buf, "%d\n", count);
}

static struct kobj_attribute buf_size_attr =
    __ATTR(asee_buf_size, 0664, asee_buf_size_show, asee_buf_size_store);
static struct kobj_attribute buf_count_attr = __ATTR_RO(asee_buf_count);

int asee_sysfs_init(void)
{
    int ret;

    asee_kobj = kobject_create_and_add("asee_mod", kernel_kobj);
    if (!asee_kobj)
        return -ENOMEM;

    ret = sysfs_create_file(asee_kobj, &buf_size_attr.attr);
    if (ret)
        goto err;

    ret = sysfs_create_file(asee_kobj, &buf_count_attr.attr);
    if (ret)
        goto err;

    return 0;

err:
    kobject_put(asee_kobj);
    return ret;
}

void asee_sysfs_exit(void)
{
    kobject_put(asee_kobj);
}