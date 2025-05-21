#include "comm.h"

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <iostream>
using namespace std;

#define ERR_EXIT(m)         \
    do                      \
    {                       \
        perror(m);          \
        exit(EXIT_FAILURE); \
    } while (0)

int CreateShm(int size)
{
    key_t key = ftok(PATHNAME, PROJ_ID);
    int shmid = shmget(key, size, IPC_CREAT | IPC_EXCL | 0666);
    if (shmid < 0)
        ERR_EXIT("shmget");
    cout << "创建共享内存成功" << endl;
    return shmid;
}

int DestroyShm(int shmid)
{
    int ret = shmctl(shmid, IPC_RMID, NULL);
    if(ret < 0)
        perror("shmctl");
    cout << "删除成功"  << endl;
    return ret;
}

int CloseShm(void* shmaddr)
{
    int ret = shmdt(shmaddr);
    if(ret < 0)
        perror("shmdt");
    cout << "关闭成功"  << endl;
    return ret;
}

int GetShm(int size)
{
    key_t key = ftok(PATHNAME, PROJ_ID);
    int shmid = shmget(key, size, IPC_CREAT);
    if (shmid < 0)
        ERR_EXIT("shmget");
    cout << "获取共享内存成功" << endl;
    return shmid;
}

