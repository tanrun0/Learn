#include "comm.h"
#include <iostream>
#include <unistd.h>
#include <cstring>

int main()
{
    int shmid = CreateShm(SIZE);
    char* ptr = (char*)shmat(shmid, nullptr, 0);
    memset(ptr, 0, SIZE);  // 清空共享内存
    NamedPipe server("server");
    while(true)
    {
        int ret = server.Wait(); // 等待，直到被唤醒
        if(ret < 0)
            break;
        cout << ptr << endl; // 直接当字符串打印
    }
    server.Close();
    CloseShm(ptr);
    DestroyShm(shmid);
    return 0;
}
