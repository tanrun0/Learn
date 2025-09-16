#pragma once
#include "Common.hpp"

class Reactor;

// using handler_t = std::function<std::string (std::string &)>;
// 对 要监听的事件的封装(fd + events) 
class Connection
{
public:
    Connection()
        : _events(0),
         _owner(nullptr)
    {}
    void SetEvents(const uint32_t &events)
    {
        _events = events;
    }
    int GetEvents()
    {
        return _events;
    }
    virtual int Send() = 0;
    virtual int Recv() = 0;
    
private:
    // 关心事件
    uint32_t _events;

    Reactor * _owner; // 回指指针，用于后续调用基座Reactor的方法，把数据设计进内核

    // handler_t _handler; // 回调函数
};