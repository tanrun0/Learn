#pragma once
#include "Common.hpp"

// 相比于UDP ，TCP需要 listen(监听，等待客户连接) 和 accept(接受客户连接，获得新的通信套接字)
const static int defaultfd = -1;
const static int backlog = 3;

// using task_t = std::function<std::string(const std::string&, InetAddr&)>; // 回调方法
using task_t = std::function<std::string()>;
using namespace tr;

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
        if(_listensockfd < 0)
        {
            LOG(LogLevel::FATAL) << "socket error";
            exit(SOCKET_ERR);
        }
        LOG(LogLevel::INFO) << "socket success";
        // 2. bind
        InetAddr local(_port); // 用缺省的ip（即监听本机所有ip）
        if(bind(_listensockfd, (struct sockaddr*)(&local.NetAddr()), local.NetAddrLen()) < 0)
        {
            LOG(LogLevel::FATAL) << "bind error";
            exit(BIND_ERR);
        }
        LOG(LogLevel::INFO) << "bind success";

        // 3. listen
        if(listen(_listensockfd, backlog) < 0)
        {
            LOG(LogLevel::FATAL) << "listen error";
            exit(LISTEN_ERR);
        }
        LOG(LogLevel::INFO) << "listen success"; 
    }
    // 4. accept
    void Run()
    {
        _isrunning = true;
        while(_isrunning)
        {
            struct sockaddr_in peer;
            socklen_t len = sizeof(peer);  // 这里要用一个变量来存储长度（后面的传参需求）
            int sockfd = accept(_listensockfd, (struct sockaddr*)&peer, &len);
            if (sockfd < 0)
            {
                LOG(LogLevel::WARNING) << "accept error";
                continue;
            }
            InetAddr addr(peer);
            LOG(LogLevel::INFO) << "accept success, peer addr : " << addr.StringAddr();
            // veersion0 -- 单进程版本
            Service(sockfd, addr);
        }
        _isrunning = false;
    }

    // 实现一个 “回声服务”，接收来自客户端的消息，然后回调 _func, 再将结果通过 sockfd 发回
    void Service(int sockfd, InetAddr& peer)
    {
        char buffer[1024];
        while(true)
        {
            ssize_t n = read(sockfd, buffer, sizeof(buffer) - 1);
            if(n > 0)
            {
                buffer[n] = 0;
                // 回显获取到的消息
                LOG(LogLevel::DEBUG) << peer.StringAddr() << " #" << buffer;
                // 回调函数
                // 1. 测试
                std::string echo_string = _func();
                // std::string echo_string = _func(buffer, peer);
                // 将结果发回
                write(sockfd, echo_string.c_str(), echo_string.size());
            }
        }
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