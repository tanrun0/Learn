#pragma once
#include "mylog.hpp"
#include "InetAddr.hpp"
#include <functional>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <strings.h>

using func_t = std::function<std::string(const std::string&, InetAddr&)>;
using namespace tr;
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
        // 2. 绑定服务端对应的 IP 和 端口
        // 2.1 填充 sockaddr_in 结构体
        struct sockaddr_in local;
        bzero(&local, sizeof(local));
        local.sin_family = AF_INET;
        local.sin_port = htons(_port);
        local.sin_addr.s_addr = INADDR_ANY; // 让后续套接字能监听本机所有IP, 一个计算机有多个IP, IP 是网络接口
        // 但是好像没办法监听公网 IP （是因为云服务器的原因吗???）
        // 可以监听本地回环 IP 地址

        // 2.2 绑定，后续套接字会接收往这个 IP(在这里是本机的所有IP) 和 端口发送的信息
        // 这里还不能用 C++ 的stacitc_cast 强转，因为 C语言里这玩意不是继承下来的，无关系
        int n = bind(_sockfd, (struct sockaddr*)(&local), sizeof(local)); 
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
        // 3. 接收来自client的信息
        while(_isrunning)
        {
            char buffer[1024];
            struct sockaddr_in sender; // 存储发送方(client)的信息
            socklen_t len = sizeof(sender);
            // 从 _sockfd 接收数据，并把发送人的信息记录到 sender 中
            ssize_t s = recvfrom(_sockfd, buffer, sizeof(buffer) - 1, 0, (struct sockaddr *)&sender, &len);
            if(s > 0)
            {
                InetAddr client(sender);  // 字节序转换
                buffer[s] = 0;
                // 处理收到的数据（单词），然后返回结果
                std::string result = _func(buffer, client);
                // 把结果发回给client
                sendto(_sockfd, result.c_str(), result.size(), 0, (struct sockaddr*)&sender, len);
            }
        }
    }

    ~Server()
    {
    }

private:
    int _sockfd; // 套接字的文件描述符
    uint16_t _port;
    // std::string ip_string; // 本机序列 IP, 但是我们绑定 INADDR_ANY
    bool _isrunning;

    func_t _func; // 回调函数，用来处理数据，将结果返回给客户端
};
