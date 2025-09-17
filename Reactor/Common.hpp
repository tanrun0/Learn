// 用来存放共同需要的东西，包括头文件
#pragma once
#include <iostream>
#include <netinet/in.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <signal.h>
#include <pthread.h>
#include <functional>
#include <string>
#include <cstring>
#include <memory>
#include <arpa/inet.h>
#include "InetAddr.hpp"
#include "Mylog.hpp"
#include <sys/epoll.h>
#include <unistd.h>
#include <fcntl.h>

// 设置通用退出码
enum ExitCode
{
    OK = 0,
    USAGE_ERR,
    SOCKET_ERR,
    BIND_ERR,
    LISTEN_ERR,
    CONNECT_ERR,
    FORK_ERR,
    Daemon_ERR,
    EPOLL_CREATE_ERR,
    EPOLL_CTL_ERR
};

void SetNonBlock(int sockfd)
{
    int fl = fcntl(sockfd, F_GETFL);
    if (fl < 0)
        return;
    fcntl(sockfd, F_SETFL, fl | O_NONBLOCK);
}