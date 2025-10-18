#include <iostream>
#include <string>
#include <cstring>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include "MyThread.hpp"

using namespace tr;

// 定义成全局的避免繁琐传参
std::string server_ip;
uint16_t server_port = 0;
int sockfd = 0;
pthread_t tid;

void Recv()
{
    while (true)
    {
        char buffer[1024];
        struct sockaddr_in peer;
        socklen_t len = sizeof(peer);
        // 从 server 接收结果
        int m = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0, (struct sockaddr *)&peer, &len);
        if (m > 0)
        {
            buffer[m] = 0;
            std::cerr << buffer << std::endl;
            // 2> /dev/pts/2 
            // 假设在第一个终端执行的客户端，我们把该终端的标准错误重定向到第二个终端上(即这个终端是所有人的 "信息显示室")
            // 原来的终端就只负责发送信息的输入
        }
    }
}

void Send()
{
    struct sockaddr_in server;
    memset(&server, 0, sizeof(server)); // 内存清 0 操作
    server.sin_family = AF_INET;
    server.sin_port = htons(server_port);
    server.sin_addr.s_addr = inet_addr(server_ip.c_str());
    while (true)
    {
        std::string input;
        std::cout << "Please Enter# ";
        std::getline(std::cin, input);
        // 把 input 发到 server
        int n = sendto(sockfd, input.c_str(), input.size(), 0, (struct sockaddr *)&server, sizeof(server));
        (void)n;
        if(input == "QUIT")
        {
            pthread_cancel(tid);
            break;
        }
    }
}

int main(int argc, char *argv[])
{
    if (argc != 3) // 接受要发送到的 服务端的 ip 和 port
    {
        std::cerr << "Usage: " << argv[0] << " server_ip server_port" << std::endl;
        return 1;
    }
    server_ip = argv[1];
    server_port = std::stoi(argv[2]);
    // 1. 创建socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
    {
        std::cerr << "socket error" << std::endl;
        return 2;
    }

    // 要用多线程实现 "收发分离"
    // 不断收消息，收 server 路由的消息
    // 自己发送信息时：把信息发给服务端，由服务端来路由。
    Mythread RECV(Recv);
    Mythread SEND(Send);

    tid = RECV.PID(); // 给全局变量赋值，用于在SEND现场结束时，也把RECV线程给退了
    RECV.Join();
    SEND.Join();

    return 0;
}