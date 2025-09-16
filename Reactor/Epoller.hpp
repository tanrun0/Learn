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
    }
    ~Epoller()
    {
        if (_epfd > 0)
            close(_epfd);
    }

private:
    int _epfd;
};