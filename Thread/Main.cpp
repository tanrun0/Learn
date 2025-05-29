#include "MyThread.hpp"
#include <unistd.h>
void func1()
{
    sleep(1); // 等一下名字设置
    char name[256];
    pthread_getname_np(pthread_self(), name, sizeof(name));
    std::cout << name << "任务执行完毕" << std::endl;
}

void func2()
{
    sleep(1);
    char name[256];
    pthread_getname_np(pthread_self(), name, sizeof(name));
    std::cout << name << "任务执行完毕" << std::endl;
}

int main()
{
    pthread_setname_np(pthread_self(), "main_thread");
    tr::Mythread t1(true, func1);
    tr::Mythread t2(true, func2);

    // t1.Detach();
    // t1.Cancel();
    t1.Join();
    t2.Join();
    sleep(3); // 让主线程慢一点退出
    std::cout << "执行完毕" << std::endl;
    return 0;
}