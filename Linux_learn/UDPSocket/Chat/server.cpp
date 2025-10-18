#include <iostream>
#include <memory>
#include "Mylog.hpp"
#include "InetAddr.hpp"
#include "server.hpp" // 网络通信的功能
#include "Route.hpp"
#include "ThreadPool.hpp"

using task_t = std::function<void()>; // 定义线程次任务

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

    // 2. 线程池（单例模式的，通过调用方法来获取唯一的实例）
    auto tp = ThreadPool<task_t>::GetInstance();


    // 3. 网络服务

    // 3.1 回调路由服务(由单个当前进程去执行任务)
    // std::unique_ptr<Server> usvr = 
    // std::make_unique<Server>(port, [&r](int sockfd, const std::string &message, InetAddr &peer){
    //     r.MessageRoute(sockfd, message, peer);    
    // }); 

    // 3.2 把任务分配给线程池里面的线程
    std::unique_ptr<Server> usvr = 
    std::make_unique<Server>(port,[&r, &tp](int sockfd, const std::string &message, InetAddr &peer){
        // 绑定参数，得到一个不需要接受参数的可调用对象(从而方便我们把任务交给以前写的线程池)
        task_t t = std::bind(&Route::MessageRoute, &r, sockfd, message, peer); 
        tp->Enqueue(t); // 把任务交给线程池
    });


    usvr->Init();
    usvr->Start();
    return 0;
}