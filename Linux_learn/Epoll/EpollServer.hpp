#pragma once

#include <iostream>
#include <memory>
#include <unistd.h>
#include <sys/epoll.h>
#include "Socket.hpp"
#include "Mylog.hpp"

using namespace SocketModel;
using namespace LogModule;

class Epollserver
{
    const static int size = 64;
    const static int defaultepfd = -1;

public:
    Epollserver(int port)
        : _listensock(std::make_unique<TcpSocket>()), _isrunning(false), _epfd(defaultepfd)
    {
        // 1. 创建listensock
        _listensock->BuildServerTcpSocket(port); // 3
        // 2. 创建epoll模型
        _epfd = epoll_create(size);
        if (_epfd < 0)
        {
            LOG(LogLevel::FATAL) << "epoll_create error";
            exit(EPOLL_CREATE_ERR);
        }
        LOG(LogLevel::INFO) << "epoll_create success: " << _epfd; // 文件描述符理论编号: 4
        // 3. 将 _listensock设置进 _epfd内核中
        struct epoll_event ev;
        ev.events = EPOLLIN;            // 关心读事件
        ev.data.fd = _listensock->Fd(); // 存储用户数据，如 fd
        int n = epoll_ctl(_epfd, EPOLL_CTL_ADD, _listensock->Fd(), &ev);
        if (n < 0)
        {
            LOG(LogLevel::FATAL) << "add listensockfd failed";
            exit(EPOLL_CTL_ERR);
        }
        LOG(LogLevel::DEBUG) << "add listensockfd sucess";
    }

    void Start()
    {
        int timeout = -1; // 非阻塞
        _isrunning = true;
        while (_isrunning)
        {
            // 先确保 listensockfd的读事件就绪了，即：有新连接到来了
            int n = epoll_wait(_epfd, _revs, size, timeout);
            switch (n)
            {
            case 0:
                LOG(LogLevel::INFO) << "time out...";
                break;
            case -1:
                LOG(LogLevel::ERROR) << "epoll error";
                break;
            default:
                Dispatcher(n);
                break;
            }
        }
        _isrunning = false;
    }

    void Dispatcher(int rnum)
    {
        LOG(LogLevel::DEBUG) << "event ready ..."; // LT: 水平触发模式--epoll默认
        for (int i = 0; i < rnum; i++)             // 遍历就绪好的每一个事件
        {
            int sockfd = _revs[i].data.fd;
            uint32_t revent = _revs[i].events; // 时间本质是位图
            if (revent & EPOLLIN)
            { // 读事件就绪
                // listensockfd ready? normal socfd ready？？
                if (sockfd == _listensock->Fd())
                {
                    // 读事件就绪 && 新连接到来
                    Accepter();
                }
                else
                {
                    // 读事件就绪 && 普通socket可读
                    Recver(sockfd);
                }
            }
        }
    }

    void Accepter()
    {
        InetAddr client;
        int sockfd = _listensock->Accept(&client);
        if (sockfd > 0)
        {
            LOG(LogLevel::INFO) << "get a new link, sockfd: "
                                << sockfd << ", client is: " << client.StringAddr();
            // 把 sockfd 加入到 _epfd中
            struct epoll_event ev;
            ev.events = EPOLLIN;
            ev.data.fd = sockfd;
            int n = epoll_ctl(_epfd, EPOLL_CTL_ADD, sockfd, &ev);
            if (n < 0)
            {
                LOG(LogLevel::FATAL) << "epoll_ctl error";
                exit(EPOLL_CTL_ERR);
            }
        }
    }

    void Recver(int sockfd)
    {
        char buffer[1024];
        // 一定读就绪了
        ssize_t n = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
        if (n > 0)
        {
            buffer[n] = 0;
            std::cout << "client say@" << buffer << std::endl;
        }
        else if (n == 0)
        {
            std::cout << "client quit" << std::endl;
            // 把对应的和 client 通信的 sockfd 从 ep模型中移除(移除的时候必须是合法的sockfd)
            int m = epoll_ctl(_epfd, EPOLL_CTL_DEL, sockfd, nullptr);
            if (m > 0)
            {
                LOG(LogLevel::INFO) << "epoll_ctl remove sockfd success: " << sockfd;
            }
            close(sockfd);
        }
        else
        {
            LOG(LogLevel::ERROR) << "recv error";
            // 2. 关闭fd
            int m = epoll_ctl(_epfd, EPOLL_CTL_DEL, sockfd, nullptr);
            if (m > 0)
            {
                LOG(LogLevel::INFO) << "epoll_ctl remove sockfd success: " << sockfd;
            }
            close(sockfd);
        }
    }
    void Stop()
    {
        _isrunning = false;
    }
    ~Epollserver()
    {
        _listensock->Close();
        if (_epfd > 0)
            close(_epfd);
    }

private:
    std::unique_ptr<Socket> _listensock; // listen套接字，监听客户端的实体
    bool _isrunning;
    int _epfd; // ep模型

    struct epoll_event _revs[size]; // 用于存放内核给用户返回的已就绪的事件
};