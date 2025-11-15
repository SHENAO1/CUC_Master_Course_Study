# embedded Linux character driver demo
测试设备驱动开发实例
=============

1. 文件说明  
	drvdemo.c		设备驱动代码  
	drvdemo_read.c		读设备测试程序代码  
	drvdemo_write.c		写设备测试程序代码  
	Makefile		编译脚本文件  
        README.md               说明文档  
2. 编译准备工作  
	编译驱动，需要内核头文件  
	步骤1)，前面的课程应已经完成了  
	`$ sudo apt update && sudo apt upgrade      `
	`$ sudo apt install cmake gcc clang gdb build-essential libelf-dev `  
	步骤2)，以下任选其一，主要是保证头文件的版本与内核版本一致  
	`$ sudo apt update && sudo apt upgrade`  
	`$ sudo apt install linux-headers-$(uname -r) #安装内核头文件，“uname -r”可返回内核版本字符串`  
	或（推荐）  
	`$ sudo apt update && sudo apt upgrade`    
	`$ sudo apt install linux-headers-generic ` 
3. 编译  
	这里需要编译内核模块，编译两个测试程序，所以使用Makefile更方便  
	`$ make`  
	`$ ll`  
	Makefile 默认编译了drvdemo模块和两个测试程序  
        确认生成了 drvdemo.ko, drvdemo_write, drvdemo_read  
4. 加载模块  
	需要动态加载模块insmod，这里也写到 Makefile 中了，所以只需  
	`$ sudo make install`  
    可以查看是否生成了设备  
    `$ cat /proc/devices | grep drvdemo ` 
    `$ ll /dev/drvdemo`  
    `$ ll /sys/class/drvdemo_class/`  
5. 写设备测试  
	`$ ./drvdemo_write "This is my driver demo. Thanks."`  
	`$ sudo dmesg | tail -n 10`  
6. 读设备测试  
	`$ ./drvdemo_read`  
7. 卸载模块  
    `$ sudo make uninstall`  
    检查设备文件是否还存在  
    `$ cat /proc/devices | grep drvdemo`  
    `$ ll /dev/drvdemo`  
    `$ ll /sys/class/drvdemo_class/`  
8. 清除编译生成的文件  
    `$ make clean`  