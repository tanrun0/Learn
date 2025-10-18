#include "Connection.hpp"
#include "Listener.hpp"
#include "Channel.hpp"
#include "Protocal.hpp"
#include "NetCal.hpp"

static void Usage(std::string proc)
{
    std::cerr << "Usage: " << proc << " port" << std::endl;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        Usage(argv[0]);
        exit(USAGE_ERR);
    }
    int port = std::stoi(argv[1]);
    

    // 第一层: 业务模块 （应用层）
    std::shared_ptr<Cal> cal = std::make_shared<Cal>();

    // 第二层：协议模块 （表示层）
    std::unique_ptr<Protocal> protocal = std::make_unique<Protocal>([&cal](Request &req){
        return cal->Excute(req);
    });
    // 第三层：构建Listener对象 （会话层）
    std::shared_ptr<Connection> conn = std::make_shared<Listener>(port);
    // 注册的方法来自 protocal 的业务
    // # std::string Excute(std::string &packag)
    conn->RegisterHandler([&protocal](std::string &inbuffer){
        LOG(LogLevel::DEBUG) << "进入 Reagister 的匿名函数";
        std::string response_str;
        while(true)
        {
            std::string package;
            if (!protocal->Decode(inbuffer, &package))  // 获取一个完整的报文
                break;
            // 我敢保证，我的packge一定是一个完整的请求，是字节流的
            response_str += protocal->Excute(package);
        }
        LOG(LogLevel::DEBUG) << "结束 Reagister 的匿名函数 " << response_str;
        return response_str;
    });


    // Reactor 反应堆基座 
    std::unique_ptr<Reactor> reactor = std::make_unique<Reactor>();
    reactor->AddConnection(conn); // 添加 listener

    reactor->Loop();

    return 0;
}