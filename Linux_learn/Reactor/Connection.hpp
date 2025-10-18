#pragma once
#include "Common.hpp"

class Reactor;

using handler_t = std::function<std::string(std::string &)>;
// 对 要监听的事件的封装(fd + events)
class Connection
{
public:
    Connection()
        : _events(0),
          _owner(nullptr)
    {
    }
    void SetEvents(const uint32_t &events)
    {
        _events = events;
    }
    int GetEvents()
    {
        return _events;
    }
    void SetOwner(Reactor *owner) // 指向基座的指针
    {
        _owner = owner;
    }
    Reactor *GetOwner()
    {
        return _owner;
    }
    void RegisterHandler(handler_t handler)
    {
        _handler = handler;
    }

    virtual void Sender() = 0;
    virtual void Recver() = 0;
    virtual void Excepter() = 0;
    // Conection 这个基类虽然没有 fd ，但是它的子类是 listensockfd 和 普通sockfd，需要getfd
    virtual int GetSockFd() = 0;

private:
    // 关心事件
    uint32_t _events;

    Reactor *_owner; // 回指指针，用于后续调用基座Reactor的方法，把数据设计进内核
public:
    handler_t _handler; // 回调函数
};