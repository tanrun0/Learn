#include "comm.hpp"

int main()
{
    // 创建命名管道
    // 构造时创建，进程结束时，自动析构
    NamedPipe fifo(PATH, FILENAME);

    Link Server(PATH, FILENAME);
    Server.LinkForRead();
    Server.Read();
    Server.Close();
}