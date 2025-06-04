#include "Mylog.hpp"


using namespace tr;
int main()
{

    // ENABLE_CONSOLE_LOG_STRATEGY();
    ENABLE_FILE_LOG_STRATEGY();
    LOG(LogLevel::DEBUG) << "hello world";
    LOG(LogLevel::ERROR) << "hello world";
    LOG(LogLevel::FATAL) << "hello world";
    LOG(LogLevel::INFO) << "hello world";
    LOG(LogLevel::INFO) << "hello world";

    return 0;
}