#include <functional>
#include <iostream>
using task_t = std::function<void()>;

void Download()
{
    std::cout << "这是一个下载任务..." << std::endl;
}