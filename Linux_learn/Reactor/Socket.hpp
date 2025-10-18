// 用模板方法模式，把需要用到的 socket 的操作都封装起来
#pragma once
#include "Common.hpp"
namespace SocketModel
{
    using namespace LogModule;
    const static int backlog = 5; // 定义静态变量（做缺省值）

    class Socket
    {
    public:
        virtual ~Socket() {}
        virtual void GetSocket() = 0;
        virtual void Bind(uint16_t port) = 0;
        virtual void Listen() = 0;
        virtual void Close() = 0;
        virtual int Accept(InetAddr *client) = 0;
        virtual int Recv(std::string *out) = 0;
        virtual int Send(const std::string &message) = 0;
        virtual int Connect(uint16_t port, const std::string &server_ip) = 0;
        virtual int Fd() = 0;

        void BuildServerTcpSocket(uint16_t port)
        {
            GetSocket();
            Bind(port);
            Listen();
        }

        void BuildClientTcpSocket()
        {
            GetSocket();
        }
    };

    const static int defaultfd = -1;
    class TcpSocket : public Socket // 继承，实现多态，后续用基类指针调用子类方法
    {
    public:
        TcpSocket()
            : _sockfd(-1)
        {
        }
        TcpSocket(int sockfd)
            : _sockfd(sockfd)
        {
        }

        ~TcpSocket() {}

        void GetSocket() override
        {
            _sockfd = ::socket(AF_INET, SOCK_STREAM, 0); // "::" 表示：调用全局命名空间中的 socket
            if (_sockfd < 0)
            {
                LOG(LogLevel::FATAL) << "socket error";
                exit(SOCKET_ERR);
            }
            LOG(LogLevel::INFO) << "socket sucess";
        }

        void Bind(uint16_t port) override
        {
            InetAddr local(port);
            int n = ::bind(_sockfd, (struct sockaddr *)&local.NetAddr(), local.NetAddrLen());
            if (n < 0)
            {
                LOG(LogLevel::FATAL) << "bind error";
                exit(BIND_ERR);
            }
            LOG(LogLevel::INFO) << "bind sucess";
        }

        void Listen() override
        {
            int n = ::listen(_sockfd, backlog);
            if (n < 0)
            {
                LOG(LogLevel::FATAL) << "listen error";
                exit(LISTEN_ERR);
            }
            LOG(LogLevel::INFO) << "listen success";
        }

        void Close() override
        {
            if (_sockfd >= 0)
                close(_sockfd);
        }

#define ACCEPT_DONE -1
#define ACCEPT_CONTINUE -2
#define ACCEPT_ERR -3
        int Accept(InetAddr *client) override // 需要用来存储 accpet 的输出型参数
        {
            socklen_t len = client->NetAddrLen();
            int fd = accept(_sockfd, (struct sockaddr *)(&client->NetAddr()), &len);
            if (fd < 0) // 可能是错误，也可能是需要重读
            {
                if (errno == EAGAIN || errno == EWOULDBLOCK)
                    return ACCEPT_DONE;
                else if (errno == EINTR) // 被中断了
                    return ACCEPT_CONTINUE;
                else
                {
                    LOG(LogLevel::WARNING) << "accept warning ...";
                    return ACCEPT_ERR;
                }
            }
            return fd; // 返回客户端用的套接字，并且直接生成 TcpSocket对象
        }

        int Recv(std::string *out) override
        {
            char buffer[4096];
            int n = recv(_sockfd, buffer, sizeof(buffer), 0);
            if (n > 0)
            {
                buffer[n] = 0;
                *out += buffer; // 直接把数据"拷贝"到缓冲区中，因为收到的可能是 “一半”，下次把下一半连上
            }
            return n;
        }

        int Send(const std::string &message) override
        {
            return send(_sockfd, message.c_str(), message.size(), 0);
        }

        int Connect(uint16_t port, const std::string &server_ip) override
        {
            InetAddr server(port, server_ip);
            return connect(_sockfd, (struct sockaddr *)&server.NetAddr(), server.NetAddrLen());
        }

        int Fd() override
        {
            return _sockfd;
        }

    private:
        int _sockfd;
    };
}
