/***   fifopeter_fixed.c  ***/
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main(void) {
  char write_fifo_name[] = "Peter";
  char read_fifo_name[] = "Lucy";
  int write_fd, read_fd;
  char buf[256];
  int len;

  // 修复问题3: 检查 mkfifo 的错误，如果文件已存在则忽略
  if (mkfifo(write_fifo_name, S_IRUSR | S_IWUSR) == -1) {
    if (errno != EEXIST) { // 只有在错误不是 "File exists" 时才退出
      printf("Fail to create FIFO %s: %s", write_fifo_name, strerror(errno));
      exit(EXIT_FAILURE);
    }
  }

  // 修复问题1: 调整 open 顺序以避免死锁
  printf("Waiting for %s...\n", read_fifo_name);
  if ((read_fd = open(read_fifo_name, O_RDONLY)) == -1) {
    printf("Fail to open FIFO %s: %s", read_fifo_name, strerror(errno));
    exit(EXIT_FAILURE);
  }
  printf("Here is %s.\n", read_fifo_name);

  if ((write_fd = open(write_fifo_name, O_WRONLY)) == -1) {
    printf("Fail to open FIFO %s: %s", write_fifo_name, strerror(errno));
    exit(EXIT_FAILURE);
  }
  printf("%s is ready.\n", write_fifo_name);


  while (1) {
    printf("Waiting for %s's message...\n", read_fifo_name);
    len = read(read_fd, buf, 255); // 从256改为255，为'\0'留出空间
    if (len > 0) {
      buf[len] = '\0';
      printf("%s: %s\n", read_fifo_name, buf);
      // 修复问题2: 使用正确的长度 3
      if (strncmp(buf, "bye", 3) == 0) {
        break;
      }
    } else if (len == 0) { // 对端关闭了管道
        printf("%s has closed the connection.\n", read_fifo_name);
        break;
    }

    printf("%s: ", write_fifo_name);
    if (fgets(buf, 256, stdin) != NULL) {
      // 修复问题4: 更安全地移除换行符
      len = strlen(buf);
      if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
      }
    
      write(write_fd, buf, strlen(buf));
      // 修复问题2: 使用正确的长度 3
      if (strncmp(buf, "bye", 3) == 0) {
        sleep(1);
        break;
      }
    } else { // stdin 输入结束 (Ctrl+D)
        break;
    }
  }

  close(write_fd);
  unlink(write_fifo_name); // Peter负责删除自己的管道
  close(read_fd);
  // Lucy的管道由lucy进程负责删除

  return EXIT_SUCCESS;
}