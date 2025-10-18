#pragma once
#include "Common.hpp"
#include "Channel.hpp"
#include "Connection.hpp"
#include "Reactor.hpp"
#include "Socket.hpp"


using namespace SocketModel;
// 针对于 listensockfd的文件描述符

class Listener : public Connection
{
public:
    Listener(int port)
        : _port(port),
          _listensockfd(std::make_unique<TcpSocket>())
    {
        _listensockfd->BuildServerTcpSocket(_port);
        SetEvents(EPOLLIN | EPOLLET);
        SetNonBlock(_listensockfd->Fd());
    }

    // listener 不需要 写
    virtual void Sender() override
    {
    }

    // 对于 listensockdf的读就绪，读 -> accpet
    virtual void Recver() override
    {
        // 得到的是  新的 用于连接客户端和服务端通信的 socket文件描述符
        InetAddr client;
        // ET 模式循环读, 因为可能不只一个连接到来
        while (true)
        {
            int sockfd = _listensockfd->Accept(&client);
            if(sockfd == ACCEPT_ERR)
                break;
            else if(sockfd == ACCEPT_CONTINUE)
                continue;
            else if(sockfd == ACCEPT_DONE)
                break;
            else
            {
                // 获得了一个 新的 sockfd
                std::shared_ptr<Connection> conn = std::make_shared<Channel>(sockfd, client);     
                // 1. 写透到内核中
                conn->SetEvents(EPOLLIN | EPOLLET);
                // 2. listener 接收新连接，并且由 listener 给 Channel 注册业务
                if(_handler != nullptr)
                    conn->RegisterHandler(_handler);
                // 3. 写到_connections中 
                GetOwner()->AddConnection(conn);
            }
        }
    }

    virtual void Excepter() override
    {
    }

    int GetSockFd() override
    {
        return _listensockfd->Fd();
    }

    ~Listener()
    {
    }

private:
    int _port;
    std::unique_ptr<Socket> _listensockfd;
};