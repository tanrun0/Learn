#include "Common.hpp"
#include "Http.hpp"

// TODO
// 有时能连上有时又不行，可能是浏览器的问题
int main(int argc, char* argv[])
{
    // signal(SIGCHLD, SIG_IGN);
    if(argc != 2)
    {
        LOG(LogLevel::FATAL) << "Usage: " << argv[0] << " port";
        exit(USAGE_ERR);
    }
    uint16_t port = std::stoi(argv[1]);
    std::unique_ptr<Http> httpsvr = std::make_unique<Http>(port);
    httpsvr->Start();
    return 0;
}