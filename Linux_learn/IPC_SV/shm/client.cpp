#include "comm.h"
#include <unistd.h>
int main()
{
    int shmid = GetShm(SIZE);
    char * ptr = (char*)shmat(shmid, nullptr, 0); // 我们把返回的地址当一个字符串指针
    for(int i = 0; i < 10; i+=2)
    {
        *(ptr + i) = 'A' + i;
        *(ptr + i + 1) = 'A' + i;
        sleep(1);
    }
    CloseShm(ptr); // 关闭共享内存（引用计数 - 1）
    return 0;
}