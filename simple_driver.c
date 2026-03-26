#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>

#define DEVICE_NAME "simple_char_device"

static int major_number;
static char message[256] = {0};
static short size_of_message;
static DEFINE_MUTEX(simple_mutex);

static int device_open(struct inode *inode, struct file *file) {
    if (!mutex_trylock(&simple_mutex)) {
        printk(KERN_ALERT "SimpleDriver: Device busy!\n");
        return -EBUSY;
    }
    printk(KERN_INFO "SimpleDriver: Device opened\n");
    return 0;
}

static ssize_t device_read(struct file *file, char __user *buffer, size_t len, loff_t *offset) {
    ssize_t bytes_to_read;

    if (*offset >= size_of_message)
        return 0;

    bytes_to_read = min((ssize_t)len, (ssize_t)(size_of_message - *offset));

    if (copy_to_user(buffer, message + *offset, bytes_to_read)) {
        return -EFAULT;
    }

    *offset += bytes_to_read;
    return bytes_to_read;
}

static ssize_t device_write(struct file *file, const char __user *buffer, size_t len, loff_t *offset) {
    size_of_message = (len > 255) ? 255 : len;

    if (copy_from_user(message, buffer, size_of_message)) {
        return -EFAULT;
    }

    message[size_of_message] = '\0';
    return size_of_message;
}

static int device_release(struct inode *inode, struct file *file) {
    mutex_unlock(&simple_mutex);
    printk(KERN_INFO "SimpleDriver: Device closed and Mutex released\n");
    return 0;
}

struct file_operations fops = {
    .owner   = THIS_MODULE,
    .open    = device_open,
    .read    = device_read,
    .write   = device_write,
    .release = device_release,
};

static int __init simple_init(void) {
    major_number = register_chrdev(0, DEVICE_NAME, &fops);
    if (major_number < 0) return major_number;
    printk(KERN_INFO "SimpleDriver: Loaded with Major %d\n", major_number);
    return 0;
}

static void __exit simple_exit(void) {
    unregister_chrdev(major_number, DEVICE_NAME);
    printk(KERN_INFO "SimpleDriver: Unloaded\n");
}

module_init(simple_init);
module_exit(simple_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Ilya");
MODULE_DESCRIPTION("A simple character device driver demonstrating mutex locking.");
