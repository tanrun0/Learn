#include "Mylog.hpp"
#include "ThreadPool.hpp"

using namespace tr;
int main()
{

    // 测试日志
    // ENABLE_CONSOLE_LOG_STRATEGY();
    // ENABLE_FILE_LOG_STRATEGY();
    // LOG(LogLevel::DEBUG) << "hello world";
    // LOG(LogLevel::ERROR) << "hello world";
    // LOG(LogLevel::FATAL) << "hello world";
    // LOG(LogLevel::INFO) << "hello world";
    // LOG(LogLevel::INFO) << "hello world";

    // 测试线程池
    // ENABLE_CONSOLE_LOG_STRATEGY();
    int cnt = 5;
    while(cnt--)
    {
        ThreadPool<task_t>::GetInstance()->Enqueue(Download);
        sleep(1);
    }
    ThreadPool<task_t>::GetInstance()->Stop();
    sleep(5);
    ThreadPool<task_t>::GetInstance()->Wait();

    return 0;
}