#pragma once
#include "Mylog.hpp"
#include<iostream>
#include<functional>
#include <sys/socket.h>
#include <netinet/in.h>
#include <cstring>
#include "InetAddr.hpp"

using namespace tr;
using func_t = std::function<void(int sockfd, const std::string&, InetAddr&)>;
class Server
{
public:
    Server(uint16_t port, func_t func)
        : _sockfd(-1),
          _port(port),
          _isrunning(false),
          _func(func)
    {
    }

    void Init()
    {
        // 1. 打开套接字文件
        _sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        if (_sockfd < 0)
        {
            LOG(LogLevel::FATAL) << "socket error!";
            exit(1);
        }
        LOG(LogLevel::INFO) << "socket success, sockfd : " << _sockfd;
        // 2. 进行服务端绑定
        struct sockaddr_in local;
        memset(&local, 0, sizeof(local));
        local.sin_family = AF_INET;
        local.sin_port = htons(_port);
        local.sin_addr.s_addr = INADDR_ANY;
        int n = bind(_sockfd, (struct sockaddr*)&local, sizeof(local));
        if(n < 0)
        {
            LOG(LogLevel::FATAL) << "bind error";
            exit(2);
        }
        LOG(LogLevel::INFO) << "bind success, sockfd : " << _sockfd;
    }
    
    void Start()
    {
        _isrunning = true;
        while(_isrunning)
        {
            char buffer[1024];
            struct sockaddr_in sender;
            socklen_t len = sizeof(sender);
            ssize_t s = recvfrom(_sockfd, buffer, sizeof(buffer) - 1, 0, (struct sockaddr*)&sender, &len);
            if(s > 0)
            {
                InetAddr client(sender);  // 字节序转换
                buffer[s] = 0;
                // TODO 这个函数是怎么调用的，函数原型是什么？
                _func(_sockfd, buffer, client);

            }
        }
    }

private:
    int _sockfd;
    uint16_t _port;
    bool _isrunning;
    func_t _func;
};