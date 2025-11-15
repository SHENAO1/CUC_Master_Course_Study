// 实验：fd_basic_io.c
// 使用基本IO操作来读写文件，使用文件描述符 file descriptor
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#define FILE_NAME "temp.log"
int main(void)
{
    int fd, size;
    char s[] = "This program is used to show how to use open(),write(),read() function.\nHave fun!\n";
    char buffer[80]; /*不幸的是，buffer 长度小于字符串 s*/
    write(1, s, sizeof(s)); /*用文件描述符显示字符串*/
    /*显示buffer与s地址*/
    printf("buffer addr: %p, string addr: %p", buffer, s);
    /*以可读写的方式打开一个文件，如果不存在则创建该文件*/
    fd = open(FILE_NAME, O_RDWR | O_CREAT, 0600);
    if (-1 == fd) {
        printf("Open or create file named \"%s\" failed.\n", FILE_NAME);
        return EXIT_FAILURE;
    }
    size = write(fd, s, sizeof(s)); /*向该文件中写入一个字符串*/
    printf("%d bytes wrote into \"%s\"\n", size, FILE_NAME);
    close(fd);
    fd = open(FILE_NAME, O_RDONLY);
    if (-1 == fd) {
     printf("Open file named \"%s\" failed.\n", FILE_NAME);
     return EXIT_FAILURE;
    }
    /*读取文件内容保存到buffer指定的字符串数组中，返回读取的字符个数*/
    size = read(fd, buffer, sizeof(buffer));
    close(fd);
    /*使用printf显示字符串*/
    printf("%d characters read from file:\n%s", size, buffer);
    return 0;
}

