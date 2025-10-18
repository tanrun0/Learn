#include <stdio.h>
#include <unistd.h>
#include <cstring>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
int main()
{
    // 让子进程写，父进程读
    int fds[2];
    if(pipe(fds) == -1)
    {
        perror("make pipe");
        exit(1);
    }

    char buffer[100];
    int id = fork();

    if (id == 0)
    {
        int i = 0;
        // child
        close(fds[0]); // 子进程把读端口关了
        while (true)
        {
            snprintf(buffer, sizeof(buffer), "我是子进程, PID: %d, 信息序列: %d\n", getpid(), ++i);
            write(fds[1], buffer, strlen(buffer)); // strlen不计算 \0
            sleep(1);
        }
        exit(0);
    }
    // father
    close(fds[1]); // 把写端口关了
    // waitpid(id, nullptr, 0);

    while(true)
    {
        // 清空缓冲区
        memset(buffer, 0, sizeof(buffer)); // 同时也进行了 \0 的设置
        int bytes = read(fds[0], buffer, sizeof(buffer) - 1); // 预留空间给 \0
        printf("父进程读取成功 (%d 字节): %s\n", bytes, buffer);
        sleep(1);
    }
    return 0;
}