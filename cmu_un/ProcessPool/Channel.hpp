#pragma once

#include <iostream>
#include <sys/types.h>
#include <unistd.h>
#include <string>
#include <cstdio>
using namespace std;
class Channel
{
public:
    Channel(int wfd, pid_t subid) : _wfd(wfd), _Subid(subid)
    {
        _name = "Channel-" + to_string(wfd) + "-" + to_string(subid);
    }

    int Wfd()
    {
        return _wfd;
    }

    pid_t SubId()
    {
        return _Subid;
    }

    string Name()
    {
        return _name;
    }

    void cend(int task_code) // 把任务写入管道
    {
        write(_wfd, &task_code, sizeof(task_code)); // 直接二进制写入，后续也要二进制读出，面相字节流
    }

    void Close()
    {
        close(_wfd);
    }

private:
    int _wfd;     // 对应的父进程的文件描述符（也是信道对应的管道文件描述符）
    pid_t _Subid; // 对应的子进程的PID
    string _name; // 管道名字
};