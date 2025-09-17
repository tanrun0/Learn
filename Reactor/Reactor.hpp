#include <memory>
#include <sys/epoll.h>
#include <unistd.h>
#include "Common.hpp"
#include "Connection.hpp"
#include "Epoller.hpp"
#include <unordered_map>


class Reactor
{
    static const int revs_num = 128;
public:
    Reactor()
        :_epoller_ptr(std::make_unique<Epoller>()),
         _isrunning(false)
    {
    }

    bool IsConnectionExitHelper(int sockfd)
    {
        if(_connections.find(sockfd) == _connections.end())
        {
            return false;
        }
        return true;
    }
    bool IsConnectionExit(std::shared_ptr<Connection> &conn)
    {
        return IsConnectionExitHelper(conn->GetSockFd());
    }
    bool IsConnectionExit(int sockfd)
    {
        return IsConnectionExitHelper(sockfd);
    }

    // 没有 fd, 只有封装了 fd 的 connection
    void AddConnection(std::shared_ptr<Connection> &conn)
    {
        if(IsConnectionExit(conn)) 
        {
            LOG(LogLevel::WARNING) << "conn is exists: " << conn->GetSockFd();
            return;
        }
        // 基座收到一个上层来的 Connection对象
        // 1. 把 fd 对应的事件写透到 ep内核中，2. 设置回指指针, 3. 把conn添加到_connections(管理起来)
        uint32_t events = conn->GetEvents();
        int sockfd = conn->GetSockFd();
        _epoller_ptr->AddEvent(sockfd, events);

        conn->SetOwner(this);

        _connections[sockfd] = conn;
    }
    // 彻底移除
    void DelConnection(int sockfd)
    {
        // 1. ep 模型(内核)中移除
        _epoller_ptr->DelEvent(sockfd);

        // 2. 从基座中移除
        _connections.erase(sockfd);

        // 3. 关闭文件描述符
        close(sockfd);

        LOG(LogLevel::INFO) << "client quit: " << sockfd;
    }
    ~Reactor()
    {

    }

private:
    // epoll 模型
    std::unique_ptr<Epoller> _epoller_ptr;

    std::unordered_map<int, std::shared_ptr<Connection>> _connections;

    bool _isrunning;

    struct epoll_event _resv[revs_num];
};