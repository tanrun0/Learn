#include "ProcessPool.hpp"

int main()
{
    ProcessPool *pp = new ProcessPool(3);
    // 1. 初始化进程池
    pp->StartPool();
    // 2. 派发任务
    pp->AllocTask(10);
    // 3. 退出进程池
    pp->CleanPool();
    delete pp;
    return 0;
}