#include "comm.h"
#include <iostream>
#include <unistd.h>
using namespace std;

int main()
{
    int shmid = CreateShm(SIZE);
    char* ptr = (char*)shmat(shmid, nullptr, 0);
    
    for(int i = 0; i < 26; i++)
    {
        cout << ptr << endl; // 直接当字符串打印
        sleep(1);
    }
    CloseShm(ptr);
    DestroyShm(shmid);
    return 0;
}
