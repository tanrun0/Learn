#pragma once
#include "Common.hpp"
#include "Connection.hpp"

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
    }

    // 写回结果
    void Sender() override
    {

    }

    // 对于 listensockdf的读就绪，读 -> accpet
    void Recver() override
    {
        // 得到的是 新的 用于连接客户端和服务端通信的 socket文件描述符
        // ET 模式循环读
        while (true)
        {
            char buffer[SIZE];                                        // 用来暂时存放每次read到的数据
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
        }
        LOG(LogLevel::DEBUG) << "Channel: Inbuffer:\n" << _inbuffer;
        if(!_inbuffer.empty()) // 有数据，回调函数处理
            _outbuffer += _handler(_inbuffer);
    }

    virtual void Excepter() override
    {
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