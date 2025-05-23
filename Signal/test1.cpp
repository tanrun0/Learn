#include <iostream>
#include <signal.h>
#include <sys/types.h>
#include <unistd.h>
using namespace std;

// void handler(int signum)
// {
//     cout << "我收到了 " << signum << " 号信号" << endl;
// }

// int main()
// {
//     signal(2, handler);
//     while (true)
//     {
//         cout << "进程PID: " << getpid() << endl;
//         sleep(1);
//     }
//     return 0;
// }

// 用 alarm 设计进程驱动程序

void handler(int signum)
{

    cout << "执行任务 1 " << endl;
    cout << "执行任务 2 " << endl;
    cout << "#########################" << endl;
    alarm(2);
}

int main()
{
    alarm(2);
    signal(SIGALRM, handler);
    while (true)
    {
    }
    return 0;
}
