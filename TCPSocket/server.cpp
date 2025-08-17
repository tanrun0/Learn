#include "server.hpp"

int count = 0;
std::string test()
{
    std::string ret = "测试回调，这是回调 " + std::to_string(count);
    count++;
    return ret;
}

int main(int argc, char* argv[])
{
    if(argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " port" << std::endl;
        exit(USAGE_ERR);
    }
    uint16_t port = std::stoi(argv[1]);
    ENABLE_CONSOLE_LOG_STRATEGY();
    std::unique_ptr<TcpServer> tsvr = std::make_unique<TcpServer>(port, test);
    tsvr->Init();
    tsvr->Run();
    return 0;
}