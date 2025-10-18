#pragma once
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <netinet/in.h>

// 网络序列 转 本机序列的封装
// 网络序列 从 recvfrom 存储后的结构体里面拿
class InetAddr
{
public:
    InetAddr(struct sockaddr_in &addr)
        : _addr(addr)
    {
        _port = ntohs(_addr.sin_port);
        _ip = inet_ntoa(_addr.sin_addr);
    }
    uint16_t Port() { return _port; }
    std::string Ip() { return _ip; }
    const struct sockaddr_in& NetAddr(){return _addr; }

    bool operator==(const InetAddr& a2) const
    {
        return a2._ip == _ip && a2._port == _port;
    }

    std::string StringAddr()
    {
        return _ip + ": " + std::to_string(_port);
    }

    ~InetAddr()
    {}

private:
    struct sockaddr_in _addr;
    std::string _ip;
    uint16_t _port;
};