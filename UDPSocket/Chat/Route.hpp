#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "InetAddr.hpp"

using namespace tr;
class Route
{
public:
    Route()
    {
    }

    bool IsExit(const InetAddr& peer) const
    {
        for(auto usr: _online_usr) // 
        {
            if(usr == peer) return true;
        }
        return false;
    }

    void AddUsr(InetAddr &peer)
    {
        LOG(LogLevel::INFO) << "添加一名在线用户: " << peer.StringAddr();
        _online_usr.push_back(peer);
    }

    void DeleteUser(InetAddr &peer)
    {
        for (auto iter = _online_usr.begin(); iter != _online_usr.end(); iter++)
        {
            if (*iter == peer)
            {
                _online_usr.erase(iter);  // erase需要迭代器删除
                break;
            }
        }
    }
    
    // 将 peer 发送的消息，转发给所有人（在线的人）
    // 首次发消息的人 == 登陆的人（在线的人）
    void MessageRoute(int sockfd, const std::string &message, InetAddr &peer) // "peer"远端发的消息
    {
        std::lock_guard<std::mutex> lock(_mtx); // 加锁，确保添加用户和广播是串行执行的
        if(!IsExit(peer)) 
        {
            AddUsr(peer); // 添加和下面的广播，访问的是临界资源
        }

        std::string sendm = peer.StringAddr() + "# " + message;

        for(auto &usr:_online_usr) // 遍历在线用户转发消息
        {
            sendto(sockfd, sendm.c_str(), sendm.size(), 0, (struct sockaddr*)&usr.NetAddr(), sizeof(usr.NetAddr()));
        }

        if(message == "QUIT")
        {
            LOG(LogLevel::INFO) << "删除一个在线用户: " << peer.StringAddr();
            DeleteUser(peer);
        }
    }

    ~Route()
    {
    }

private:
    std::vector<InetAddr> _online_usr; // 这个也是公共资源
    std::mutex _mtx; // 锁
};