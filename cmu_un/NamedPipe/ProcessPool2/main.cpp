#include "ProcessPool.hpp"

int main()
{
    ProcessPool pool;
    pool.Start(3);
    pool.PrintChannels();
    pool.AllocTasks(10);
    pool.Destroy();
    return 0;
}