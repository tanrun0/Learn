#pragma once
#include <iostream>
#include "InetAddr.hpp"
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <signal.h>
#include <pthread.h>
#include <functional>

// 相比于UDP ，TCP需要 listen(监听，等待客户连接) 和 accept(接受客户连接，获得新的通信套接字)
const static int defaultfd = -1;

using task_t = std::function<void()>; // 回调方法

class TcpServer
{
public:
    TcpServer(uint16_t port, task_t func)
        : _port(port), _listensockfd(defaultfd), _isrunning(false), _func(func)
    {
    }

    void Init()
    {
        // 1. socket 
        _listensockfd = socket(AF_INET, SOCK_STREAM, 0);

        // 2. bind


        // 3. listen


        // 4. accept
    }

    ~TcpServer()
    {

    }

private:
    uint16_t _port;
    int _listensockfd;
    bool _isrunning;
    task_t _func;
};