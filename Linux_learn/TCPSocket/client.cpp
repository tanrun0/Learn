#include "Common.hpp"
using namespace tr;
int main(int argc, char* argv[])
{
    if(argc != 3)
    {
        std::cerr << "Usage: " << argv[0] << " ip" << " port" << std::endl;
        exit(USAGE_ERR);
    }
    // 客户端是连接 服务端监听的 ip 和 端口
    std::string serverip = argv[1];
    uint16_t serverport = std::stoi(argv[2]);

    // 创建 socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0)
    {
        LOG(LogLevel::FATAL) << "socket error";
        exit(SOCKET_ERR);
    }
    
    InetAddr serveraddr(serverport, serverip);
    if(connect(sockfd, (struct sockaddr*)(&serveraddr.NetAddr()), serveraddr.NetAddrLen()) < 0)
    {
        LOG(LogLevel::FATAL) << "connect error";
        exit(CONNECT_ERR);
    }
    while(true)
    {
        std::string line;
        std::cout << "Please Enter@ ";
        std::getline(std::cin, line);

        write(sockfd, line.c_str(), line.size());

        char buffer[1024];
        ssize_t n = read(sockfd, buffer, sizeof(buffer) - 1);
        if(n > 0)
        {
            buffer[n] = 0;
            std::cout << "server echo# " << buffer << std::endl;
        }
    }
    close(sockfd);
    return 0;
}