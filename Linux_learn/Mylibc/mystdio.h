#pragma once

#define MAXSIZE 1024

#define FLUSH_N 0
#define FLUSH_L 1
#define FLUSH_F 2

struct IO_FILE
{
    int flag;
    int fileno;
    char outbuffer[MAXSIZE];
    int cap;
    int size;
};

typedef struct IO_FILE MYFILE;

MYFILE* myfopen(const char* pathname, const char* mode);
int myfwrite(const void* ptr, int num, MYFILE* stream); //void* ptr这使得 mfwrite 函数能够接受任意类型的数据缓冲区。
void myfflush(MYFILE* stream);
void myfclose(MYFILE* stream);

