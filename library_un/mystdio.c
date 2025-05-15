#include "mystdio.h"
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

MYFILE* myfopen(const char* pathname, const char* mode)
{
    // opne时，如果对不存在的文件，那就要创建文件并且初始化FILE结构体
    int fd = -1; // 代表 open失败
    // 对于不同的打开方式，我们主要通过更新它的 FILE 来体现文件不同的状态
    if(strcmp(mode, "r") == 0)
    {
        fd = open(pathname, O_RDONLY); // 封装系统调用
    }
    else if(strcmp(mode, "w") == 0)
    {
        fd = open(pathname, O_CREAT|O_WRONLY|O_TRUNC, 06660);
    }
    else if(strcmp(mode, "a") == 0)
    {
        fd = open(pathname, O_CREAT|O_WRONLY|O_APPEND, 06660);
    }
    if(fd < 0) return NULL; // 代表开失败了
    MYFILE* mf = (MYFILE*)malloc(sizeof(MYFILE)); // 申请MYFILE结构体，给新的文件
    if(!mf) // 分配失败
    {
        close(fd);
        return NULL;
    }
    mf -> fileno = fd;
    mf -> flag = FLUSH_L; // 我们默认用行刷新，简单一点
    mf -> size = 0;
    mf -> cap = MAXSIZE;

    return mf;
}
int myfwrite(const void* ptr, int num, MYFILE* stream)
{
    // 语言层写到缓冲区，本质是拷贝
    memcpy(stream->outbuffer + stream->size, ptr, num);
    stream -> size += num;
    if(stream -> size > 0 && stream -> flag == FLUSH_L && stream -> outbuffer[stream->size - 1] == '\n')
    {
        myfflush(stream);
    }
    return num;
}
void myfflush(MYFILE* stream)
{
    if(stream->size > 0)
    {
        write(stream->fileno, stream->outbuffer, stream->size);
        // 刷新到外设
        fsync(stream->fileno);
        stream->size = 0;
    }
}
void myfclose(MYFILE* stream)
{
    if(stream->size > 0)
    {
        myfflush(stream);
    }
    close(stream->fileno);
}

