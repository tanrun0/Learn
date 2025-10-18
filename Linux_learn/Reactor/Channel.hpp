#pragma once
#include "Common.hpp"
#include "Reactor.hpp"

class Connection;

using namespace LogModule;
// 普通文件描述符
class Channel : public Connection
{
#define SIZE 1024
public:
    Channel()
    {
    }

    Channel(int sockfd, InetAddr client)
        : _sockfd(sockfd),
          _client(client)
    {
        SetNonBlock(_sockfd);
    }

    // 写回结果
    void Sender() override
    {
        while (true)
        {
            ssize_t n = send(_sockfd, _outbuffer.c_str(), _outbuffer.size(), 0);
            if (n > 0)
            {
                _outbuffer.erase(0, n);
                if (_outbuffer.empty()) // 写完了
                    break;
            }
            else if (n == 0) // 对端关闭
                break;
            else
            {
                if (errno == EAGAIN || errno == EWOULDBLOCK)
                    break;
                else if (errno == EINTR)
                    continue;
                else
                {
                    Excepter();
                    return;
                }
            }
        }

        // 1. 可能写缓冲区被写满了，写不就绪了
        if (!_outbuffer.empty()) // 数据还没发完，则需要添加对写事件的关心
        {
            // 开启对写事件的关心
            GetOwner()->EnableReadWrite(_sockfd, true, true);
        }
        else // 如果写完了，则只需要关心读事件，写事件不用关心
        {
            GetOwner()->EnableReadWrite(_sockfd, true, false);
        }
    }

    // 对于普通报文，读：
    // 1. 循环读，读到 EAGIAN 确保本轮读完；2.
    void Recver() override
    {
        LOG(LogLevel::DEBUG) << "进入 Channel Recver";
        // 得到的是 新的 用于连接客户端和服务端通信的 socket文件描述符
        // ET 模式循环读
        char buffer[SIZE]; // 用来暂时存放每次read到的数据
        while (true)
        {
            buffer[0] = 0;                                            // 清空字符串
            ssize_t n = recv(_sockfd, buffer, sizeof(buffer) - 1, 0); // 非阻塞读
            if (n > 0)
            {
                buffer[n] = 0;
                _inbuffer += buffer; // 需要找到 \0, 添加\0之前的 , 不会添加\0
            }
            else if (n == 0) // 对端关闭链接了
            {
                Excepter();
                return;
            }
            else
            {
                if (errno == EAGAIN || errno == EWOULDBLOCK)
                    break;
                else if (errno == EINTR)
                    continue;
                else
                {
                    Excepter();
                    return;
                }
            }
            LOG(LogLevel::DEBUG) << "卡死了???";
        }
        LOG(LogLevel::DEBUG) << "Channel: Inbuffer:\n"
                             << _inbuffer;
        std::string resp;
        if (!_inbuffer.empty()) // 有数据，回调业务(这个业务就是 Netcal 业务)
        {
            std::string resp = _handler(_inbuffer);
            LOG(LogLevel::DEBUG) << "Channel: Handler resp: " << resp;
            _outbuffer += resp; // 把处理结果添加到 _outbuffer 中
        }

        if (!_outbuffer.empty()) // 不为空即为：写就绪，直接发
        {
            LOG(LogLevel::DEBUG) << "Channel: 调用 Sender 发送数据";
            Sender(); // 业务处理结果直接发回
        }

        LOG(LogLevel::DEBUG) << "Channel Recver 结束";
    }

    void Excepter() override
    {
        // 所有的异常，都用这个函数解决
        LOG(LogLevel::DEBUG) << "有异常出现";
        GetOwner()->DelConnection(_sockfd);
    }

    int GetSockFd() override
    {
        return _sockfd;
    }

private:
    int _sockfd;
    InetAddr _client;
    std::string _inbuffer; // 充当缓冲区, 因为我们一次 read 到的数据不一定是一条完整的报文
    std::string _outbuffer;
};