#pragma once
#include "Common.hpp"

// 设计一个类，用于快速获取“ 网络 <-> 本机 ”的序列
class InetAddr
{
public:
    // 构造函数，网络序列或者主机序列都可以构造
    InetAddr(){} // 默认构造函数
    // 网络 -> 主机
    InetAddr(struct sockaddr_in &addr)
        : _addr(addr)
    {
        _port = ntohs(_addr.sin_port);
        char ipbuffer[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &_addr.sin_addr, ipbuffer, INET_ADDRSTRLEN);
        _ip = ipbuffer;
    }
    // 主机 -> 网络
    InetAddr(uint16_t port, const std::string &ip = "") // 缺省参数
        : _port(port), _ip(ip)
    {
        memset(&_addr, 0, sizeof(_addr));
        _addr.sin_family = AF_INET;
        _addr.sin_port = htons(_port);
        if (_ip.empty())
        {
            // 注意，直接赋值用 s_addr
            _addr.sin_addr.s_addr = INADDR_ANY; // 用于服务端监听所有IP
        }
        else
        {
            inet_pton(AF_INET, _ip.c_str(), &_addr.sin_addr);
        }
    }
    // 调用接口
    std::string Ip() { return _ip; }
    uint16_t Port() { return _port; }
    const struct sockaddr_in &NetAddr() { return _addr; }
    socklen_t NetAddrLen() { return sizeof(_addr); }
    bool operator==(const InetAddr &addr)
    {
        return addr._ip == _ip && addr._port == _port;
    }

    std::string StringAddr()
    {
        return _ip + ":" + std::to_string(_port);
    }

    ~InetAddr()
    {
    }

private:
    // 网络
    struct sockaddr_in _addr;
    // 主机
    uint16_t _port;
    std::string _ip;
};