#pragma once
#include <sys/epoll.h>
#include "Common.hpp"

using namespace LogModule;

const static int size = 64;

class Epoller
{
public:
    Epoller()
    {
        _epfd = epoll_create(size);
        if (_epfd < 0)
        {
            LOG(LogLevel::FATAL) << "epoll_create error";
            exit(EPOLL_CREATE_ERR);
        }
        LOG(LogLevel::INFO) << "create epoll success: " << _epfd;
    }
    void ModEventHelper(int sockfd, uint32_t events, int op)
    {
        struct epoll_event ev;
        ev.events = events;
        ev.data.fd = sockfd;
        int n = epoll_ctl(_epfd, op, sockfd, &ev);
        if(n < 0)
        {
            LOG(LogLevel::FATAL) << "epoll_ctl error";
            exit(EPOLL_CTL_ERR);
        }
    }
    void AddEvent(int sockfd, uint32_t events)
    {
        ModEventHelper(sockfd, events, EPOLL_CTL_ADD);
    }
    void DelEvent(int sockfd)
    {
        // 只负责从 ep模型里删除，不负责关闭 sockfd
        int n = epoll_ctl(_epfd, EPOLL_CTL_DEL, sockfd, nullptr);
        if(n < 0)
        {
            LOG(LogLevel::FATAL) << "epoll_ctl error";
            exit(EPOLL_CTL_ERR);
        }
    }
    void ModEvents(int sockfd, uint32_t events)
    {
        ModEventHelper(sockfd, events, EPOLL_CTL_MOD);
    }
    int WaitEvents(struct epoll_event revs[], int maxnum, int timeout)
    {
        LOG(LogLevel::DEBUG) << "进入 WaitEvents";
        int n = epoll_wait(_epfd, revs, maxnum, timeout);
        if (n < 0)
        {
            LOG(LogLevel::WARNING) << "epoll_wait error";
        }
        else if (n == 0)
        {
            LOG(LogLevel::WARNING) << "epoll_wait timeout";
        }
        else
        {
            // TODO
        }
        LOG(LogLevel::DEBUG) << "WaitEvents 结束";
        return n;
    }
    ~Epoller()
    {
        if (_epfd > 0)
            close(_epfd);
    }
    
private:
    int _epfd;
};