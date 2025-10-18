#pragma once
#include <iostream>
#include <memory>
#include <sys/wait.h>
#include <functional>
#include "Socket.hpp"


using namespace SocketModel;
using namespace LogModule;

using server_t = std::function<void(std::shared_ptr<Socket> &, InetAddr &)>;

class TcpServer
{
public:
    TcpServer(uint16_t port)
        : _port(port), _isrunning(false), _listentcpsocketptr(std::make_unique<TcpSocket>())
    {
        _listentcpsocketptr->BuildServerTcpSocket(_port); // listen 调用完了
    }

    void Start(server_t _service)
    {
        _isrunning = true;
        while (_isrunning)
        {
            InetAddr client;
            LOG(LogLevel::DEBUG) << "accept waiting" ;
            auto serversock = _listentcpsocketptr->Accept(&client);
            // 1. 和client通信的serversock（隐式类型直接转换成对应的TCPSOCKET 对象了） 2. client 网络地址
            if (serversock == nullptr)
                continue;
            LOG(LogLevel::DEBUG) << "accept success ..." << client.StringAddr();;

            // 下面正式开始服务(用多进程，利用孙子进程变成孤儿进程)
            pid_t pid = fork();
            if (pid < 0)
            {
                LOG(LogLevel::FATAL) << "fork error ...";
                exit(FORK_ERR);
            }
            else if (pid == 0)
            {
                // 子进程
                _listentcpsocketptr->Close(); // 把不必要的文件描述符关掉？？
                if (fork() > 0)               // 也就是当前这个进程
                    exit(OK);                 // 把子进程退出了，不然父进程等不到，无法继续进行
                // 这里是孙子进程，变成孤儿进程
                _service(serversock, client);
                serversock->Close();
                exit(OK);
            }
            else
            {
                serversock->Close();
                pid_t rid = ::waitpid(pid, nullptr, 0);
                (void)rid;
            }
        }
        _isrunning = false;
    }
    ~TcpServer() {}
private:
    uint16_t _port;
    bool _isrunning;
    std::unique_ptr<Socket> _listentcpsocketptr;
};