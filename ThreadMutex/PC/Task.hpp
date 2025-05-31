#pragma once
#include <iostream>
#include <unistd.h>
#include <functional>

using task_t = std::function<void()>;

void Download()
{
    std::cout << "我是一个下载任务..." << std::endl;
    sleep(5);

}
