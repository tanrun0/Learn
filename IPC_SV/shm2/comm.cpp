#include "comm.h"

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <iostream>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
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
    if (ret < 0)
        perror("shmctl");
    cout << "删除成功" << endl;
    return ret;
}

int CloseShm(void *shmaddr)
{
    int ret = shmdt(shmaddr);
    if (ret < 0)
        perror("shmdt");
    cout << "关闭成功" << endl;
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

NamedPipe::NamedPipe(string who)
{
    _who = who;
    if (who == "server")
    {
        int ret = mkfifo(PIPENAME, 0666);
        if (ret < 0)
            ERR_EXIT("mkfifo");
        cout << "命名管道创建成功" << endl;
        _fd = open(PIPENAME, O_RDONLY);
    }
    else if (who == "client")
    {
        _fd = open(PIPENAME, O_WRONLY);
    }
}

int NamedPipe::Wake() // 通过往命名管道写信息来唤醒服务端
{
    int flag = 1;
    int n = write(_fd, &flag, sizeof(flag));
    if (n < 0)
        ERR_EXIT("write");
    return 0;
}

int NamedPipe::Wait()
{
    int buf = 0;
    int n = read(_fd, &buf, sizeof(buf));
    if (n == 0)
    {
        cout << "client quit... now server quit" << endl;
        return -1;
    }
    return 0;
}
void NamedPipe::Close()
{
    close(_fd);
}

NamedPipe::~NamedPipe()
{
    if (_who == "server")
    {
        int u = unlink(PIPENAME);
        if (u < 0)
            ERR_EXIT("unlink");
        cout << "unlink " << PIPENAME << "sucess" << endl;
    }
}
