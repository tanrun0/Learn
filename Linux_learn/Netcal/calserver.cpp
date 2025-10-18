#include "Common.hpp"
#include "Server.hpp"
#include "NetCal.hpp"
#include "Protocal.hpp"

using namespace Log;
using namespace SocketModel;
int main(int argc, char * argv[])
{
    if(argc != 2)
    {
        LOG(LogLevel::FATAL) << "Usage: " << argv[0] << " port";
        exit(USAGE_ERR);
    }

    std::cout << "服务器启动，守护进程" << std::endl;
    int ret = daemon(0, 0); // 守护进程

    if(ret < 0)
    {
        LOG(LogLevel::FATAL) << "daemon";
        exit(Daemon_ERR);
    }
    // ENABLE_FILE_LOG_STRATEGY();
    // 1. 顶层(业务是： cal对象的 Excute)
    std::unique_ptr<Cal> cal = std::make_unique<Cal>();

    // 2. 协议层
    std::unique_ptr<Protocal> protocal = std::make_unique<Protocal>(
        [&cal](Request &req){return cal->Excute(req);}
    );

    // 3. 服务器层
    std::unique_ptr<Server> tsvr = std::make_unique<Server>(
        std::stoi(argv[1]), [&protocal](std::shared_ptr<Socket> &sock, InetAddr &client){
            return protocal->GetRequest(sock, client);
        }
    );

    tsvr->Start();

    
    return 0;
}