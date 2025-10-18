#include "comm.h"
#include <unistd.h>

int main()
{
    int shmid = GetShm(SIZE);
    char * ptr = (char*)shmat(shmid, nullptr, 0); // 我们把返回的地址当一个字符串指针
    NamedPipe client("client");
    char c = 'A';
    for(int i = 0; i < 10; i+=2, c++)
    {
        sleep(1);
        *(ptr + i) = c;
        sleep(1);
        *(ptr + i + 1) = c;
        client.Wake(); // 写完才唤醒服务端来读
    }
    client.Close();
    CloseShm(ptr); // 关闭共享内存（引用计数 - 1）
    return 0;
}