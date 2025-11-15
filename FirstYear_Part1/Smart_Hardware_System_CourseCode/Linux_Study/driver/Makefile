##Makefile
MODULE_NAME = drvdemo
CONFIG_MODULE_SIG=n
ifneq ($(KERNELRELEASE),)
#$(MODULE_NAME)-objs := drvdemo.o
obj-m := $(MODULE_NAME).o
else
KERNEL_DIR = /lib/modules/`uname -r`/build
MODULEDIR := $(shell pwd)
all: modules drvdemo_write drvdemo_read
.PHONY: all modules clean install uninstall distclean
default: all
modules: $(MODULE_NAME).c
	$(MAKE) -C $(KERNEL_DIR) M=$(MODULEDIR) modules
drvdemo_read: drvdemo_read.c
	$(CC) -o $@ $@.c
drvdemo_write: drvdemo_write.c
	$(CC) -o $@ $@.c
install: modules
	#插入模块
	insmod $(MODULE_NAME).ko
	#修改设备节点权限
	chmod 666 /dev/$(MODULE_NAME)
	#显示内核信息，最后5行
	dmesg | tail -n 5
uninstall:
	rmmod $(MODULE_NAME)
	#显示内核信息，最后5行
	dmesg | tail -n 5
clean distclean:
	rm -f *.o *.mod.c .*.*.cmd *.ko Mod*.* mo*.* *.mod
	rm -rf .tmp_versions
	rm -f drvdemo_write drvdemo_read
endif
