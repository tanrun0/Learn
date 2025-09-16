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

    ~Reactor()
    {

    }
    void AddConnection()
    {

    }
    void DelConnection()
    {

    }

private:
    // epoll 模型
    std::unique_ptr<Epoller> _epoller_ptr;

    std::unordered_map<int, std::shared_ptr<Connection>> _connections;

    bool _isrunning;

    struct epoll_event _resv[revs_num];
};