#pragma once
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
        : _epoller_ptr(std::make_unique<Epoller>()),
          _isrunning(false)
    {
    }

    bool IsConnectionExitHelper(int sockfd)
    {
        if (_connections.find(sockfd) == _connections.end())
            return false;
        else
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
    int LoopOnce(int timeout)
    {
        LOG(LogLevel::DEBUG) << "进入 LoopOnce";
        return _epoller_ptr->WaitEvents(_resv, revs_num, timeout);
    }
    // 启动函数
    void Loop()
    {
        if (_connections.empty())
            return;
        _isrunning = true;
        int timeout = -1; // wait 等到有事件到来
        while (_isrunning)
        {
            PrintConnection(); // debug
            int n = LoopOnce(timeout);
            Dispatcher(n);
        }
        _isrunning = false;
    }

    void Dispatcher(int rnum)
    {
        LOG(LogLevel::DEBUG) << "有 " << rnum << "个 fd 就绪"; 
        for (int i = 0; i < rnum; i++)
        {
            int sockfd = _resv[i].data.fd;
            uint32_t revents = _resv[i].events; // 就绪的事件
            // 1. 将所有的异常处理，统一转化成IO错误 2. 所有的IO异常，统一转换成为一个异常处理函数
            // 后续让 Recv() 和 Send() 自行去处理异常（比如异常后连接关闭，则 Recv和Send 会处理
            if (revents & EPOLLERR)
                revents |= (EPOLLIN | EPOLLOUT); // 1. 将所有的异常处理，统一转化成IO错误
            if (revents & EPOLLHUP)
                revents |= (EPOLLIN | EPOLLOUT); // 1. 将所有的异常处理，统一转化成IO错误

            if (revents & EPOLLIN)
            {
                // 读事件就绪, 用不用区分是否异常?不用
                // 读事件就绪，还用不用区分是listenfd还是普通socketfd？不用
                if (IsConnectionExit(sockfd))
                    _connections[sockfd]->Recver();
            }
            if (revents & EPOLLOUT)
            {
                // 写事件就绪
                if (IsConnectionExit(sockfd))
                    _connections[sockfd]->Sender();
            }
        }
        LOG(LogLevel::DEBUG) << "Dispatcher 结束";
    }

    // 没有 fd, 只有封装了 fd 的 connection
    void AddConnection(std::shared_ptr<Connection> &conn)
    {
        if (IsConnectionExit(conn))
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
    void EnableReadWrite(int sockfd, bool read, bool write)
    {
        // 0. 不要重复添加
        if (!IsConnectionExit(sockfd))
        {
            LOG(LogLevel::WARNING) << "EnableReadWrite, conn is exists: " << sockfd;
            return;
        }

        // 1. 修改当前sockfd对应的connection关心的事件
        uint32_t new_event = (EPOLLET | (read ? EPOLLIN : 0) | (write ? EPOLLOUT : 0));
        _connections[sockfd]->SetEvents(new_event);

        // 2. 写透到内核，调整sockfd对特定事件的关心
        _epoller_ptr->ModEvents(sockfd, new_event);
    }
    void Stop()
    {
        _isrunning = false;
    }
    void PrintConnection()
    {
        std::cout << "当前Reactor正在进行管理的fd List:";
        for (auto &conn : _connections)
        {
            std::cout << conn.second->GetSockFd() << " ";
        }
        std::cout << "\r\n";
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