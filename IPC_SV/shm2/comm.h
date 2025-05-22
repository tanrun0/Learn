#ifndef _COMM_
#define _COMM_

#include <stdio.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string>

#define SIZE 1024

#define PIPENAME "tp"

// ftok 参数
#define PATHNAME "."
#define PROJ_ID 0x6666

using namespace std;

// 功能上：用户端：写，服务端：读。
// 服务端创建，用户端获取，服务端删除
// 对系统调用封装实现
int CreateShm(int size);
int DestroyShm(int shmid);
int GetShm(int size);
int CloseShm(void *shmaddr);

#endif // 条件编译，确保头文件只被包含一次

class NamedPipe
{
public:
    NamedPipe(string who);
    int Wake();
    int Wait();
    ~NamedPipe();
    void Close();

private:
    int _fd;
    string _who;
};