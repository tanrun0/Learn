#include <iostream>
#include <memory>
#include "Mylog.hpp"
#include "InetAddr.hpp"
#include "server.hpp" // 网络通信的功能
#include "Route.hpp"

using namespace tr;
int main(int argc, char* argv[]) // 接收命令行参数
{
    if(argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " port" << std::endl;
        return 1;
    }
    uint16_t port = std::stoi(argv[1]);
    ENABLE_CONSOLE_LOG_STRATEGY();

    // 1. 路由服务
    Route r;

    // 2. 网络服务
    std::unique_ptr<Server> usvr = 
    std::make_unique<Server>(port, [&r](int sockfd, const std::string &message, InetAddr &peer){
        r.MessageRoute(sockfd, message, peer);
    }
        ); // 回调路由服务

    usvr->Init();
    usvr->Start();
    return 0;
}