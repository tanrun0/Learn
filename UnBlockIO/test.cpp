#include <iostream>
#include <unistd.h>
#include <fcntl.h>

void SetNoBlock(int fd)
{
    int fl = fcntl(0, F_GETFL);
    if(fl < 0)
    {
        perror("fcntl error");
        return;
    }
    fcntl(0, F_SETFL, fl | O_NONBLOCK);
}
int main()
{
    SetNoBlock(0); // 设置非阻塞
    while(true)
    {
        char buffer[1024] = {0};
        // 从键盘读取数据，不会阻塞读。
        // 读不到就返回: <0 认为："出错"。   
        // ==0是：写端已经关闭且无数据残留
        ssize_t read_size = read(0, buffer, sizeof(buffer) - 1);
        if(read_size < 0)
        {
            // 非阻塞无数据
            // 这两种"错误"代表暂无数据，重试可能成功
            // 两个错误码值相同，但是历史与系统的原因所以最好两个都判断
            if (errno == EAGAIN || errno == EWOULDBLOCK) 
            {
                printf("数据暂未就绪...\n"); // 这才是无输入时的正确提示
                sleep(1);
            }
            // 真正的错误
            else
            {
                perror("read error"); // 其他错误（如文件描述符无效）
            }
            continue;
        }
        printf("input: %s", buffer);
    }
    int a = 10;
    return 0;
}
