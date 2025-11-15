/*******drivedemo.c*****/
#ifndef __KERNEL__
#define __KERNEL__
#endif
#ifndef MODULE
#define MODULE
#endif
/***********头文件******************************/
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/kernel.h> /* printk() */
#include <linux/fs.h>     /* file operations */
#include <linux/errno.h>  /* error codes */
#include <linux/types.h>  /* size_t */
#include <linux/proc_fs.h>
#include <linux/fcntl.h> /* O_ACCMODE */
#include <linux/uaccess.h>
#include <linux/cdev.h>

/***********定义常量、变量、函数******************/
#define DEVICE_NAME "drvdemo"
#define MAX_BUF_LEN 1024
static char *drv_buf;
static int WRI_LENGTH = 0;
static dev_t devnum = 0;
static struct cdev *my_cdev = NULL;
static struct device *my_dev = NULL;
static struct class *dev_class = NULL;

static ssize_t dev_write(struct file *, const char *, size_t, loff_t *);
static ssize_t dev_read(struct file *, char *, size_t, loff_t *);
static int dev_open(struct inode *, struct file *);
static void reverse_dev_buffer(void);
//static long demo_ioctl(struct file *, unsigned int, unsigned long);
/***********定义驱动接口结构体***********************/
static struct file_operations dev_fops = {
        owner : THIS_MODULE,
        open : dev_open,
        read : dev_read,
        write : dev_write,
	//There's nothing to do for the following operations
        //llseek:demo_llseek(),
        //ioctl:demo_ioctl,
        //release : demo_release,
    };

/***********子函数**************************************/
/*******将缓冲区内容逆序****/
static void reverse_dev_buffer(void){
    int i;
    char tmp;
    printk(DEVICE_NAME " buffer before reverse: \"%s\".\n", drv_buf);
    for (i=0; i < (WRI_LENGTH >> 1); i++) {
        tmp = drv_buf[WRI_LENGTH - 1-i];
        drv_buf[WRI_LENGTH - 1-i] = drv_buf[i];
        drv_buf[i] = tmp;
    }
    printk(DEVICE_NAME " buffer after reverse: \"%s\".\n", drv_buf);
    printk(DEVICE_NAME " buffer content reversed.\n");
}
/***********dev_open()函数**************/
static int dev_open(struct inode* node, struct file *filp){
    printk(DEVICE_NAME " device opened.\n");
    return 0;
}
/***********dev_read()函数***********************/
static ssize_t dev_read(struct file *filp, char *buffer, size_t count, loff_t *ppos){
    ssize_t rz = 0;
    if (count > WRI_LENGTH)
        count = WRI_LENGTH;
    printk(DEVICE_NAME " read buffer address: %p.\n", drv_buf);
    rz = copy_to_user(buffer, drv_buf, count);
    printk(DEVICE_NAME " user read data from driver\n");
    return count - rz;
}
/**********dev_write()函数***********************/
static ssize_t dev_write(struct file *filp, const char *buffer, size_t count, loff_t *ppos){
    ssize_t rz = 0;
    printk(DEVICE_NAME " input %ld bytes string: \"%s\".\n", count, buffer);
    if (count > MAX_BUF_LEN)
        count = MAX_BUF_LEN;
    printk(DEVICE_NAME " write buffer address: %p.\n", drv_buf);
    WRI_LENGTH = count;
    rz = copy_from_user(drv_buf, buffer, count);
    printk(DEVICE_NAME " user write data to driver\n");
    reverse_dev_buffer();
    return count - rz;
}
/**********dev_init()函数***********************/
static int __init __dev_init(void){
    int result;
    // 1. allocate cdev instance.
    my_cdev = cdev_alloc();
    if (NULL == my_cdev){
	printk(KERN_INFO "Cannot allocate cdev object.");
	return 0;
    }
    result = alloc_chrdev_region(&devnum, 0, 3, DEVICE_NAME);
    if (result < 0){
	printk(KERN_INFO "Cannot allocate major number.");
	return -1;
    }
    // 2. initialize cdev object.
    cdev_init(my_cdev, &dev_fops);
    // 3. register cdev object.
    result = cdev_add(my_cdev, devnum, 3);
    if (result<0) {
        printk(DEVICE_NAME " initialized failure\n");
	unregister_chrdev_region(devnum, 3);
        return result;
    }
    // 4. creating class
    dev_class = class_create("drvdemo_class");
    if (NULL == dev_class){
        printk(DEVICE_NAME " Cannot create the device class.");
	unregister_chrdev_region(devnum, 3);
	return -1;
    }
    // 5. creating device
    my_dev = device_create(dev_class, NULL, devnum, NULL, DEVICE_NAME);
    if (NULL == my_dev){
	printk(DEVICE_NAME " Cannot create the device.");
	class_destroy(dev_class);
	unregister_chrdev_region(devnum, 3);
	return -1;
    }
    if (0 == (drv_buf = kmalloc(MAX_BUF_LEN, GFP_KERNEL))){
	printk(KERN_INFO "Cannot allocate memory to the kernel.");
	return -1;
    }
    printk(DEVICE_NAME " driver buffer address: %p.\n", drv_buf);
    printk(KERN_INFO "Device driver insert done.");
    return 0;
}
/**********dev_exit()函数***********************/
static void __exit __dev_exit(void){
    kfree(drv_buf);
    drv_buf = NULL;
    device_destroy(dev_class, devnum);
    class_destroy(dev_class);
    cdev_del(my_cdev);
    unregister_chrdev_region(devnum, 3);
    printk(DEVICE_NAME " unloaded\n");
}
/*********dev_ioctl***********
static long dev_ioctl(struct file *filep, unsigned int cmd, unsigned long arg){
    switch(cmd){
        case REG0_W:
            if (1 == (int)arg){
                reverse();
                printk("reverse driver buffer\n");
            }
        default:
            printk("do nothing\n");
    }
    return 0;
}*/
/**********系统调用模块接口***********************/
module_init(__dev_init);
module_exit(__dev_exit);
/******* *******/
MODULE_LICENSE("Dual BSD/GPL");
MODULE_AUTHOR("Laoliu@CUC");
MODULE_DESCRIPTION("char driver demo");
