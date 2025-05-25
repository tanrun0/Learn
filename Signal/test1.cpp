#include <iostream>
#include <signal.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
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

// void handler(int signum)
// {

//     cout << "执行任务 1 " << endl;
//     cout << "执行任务 2 " << endl;
//     cout << "#########################" << endl;
//     alarm(2);
// }

// int main()
// {
//     alarm(2);
//     signal(SIGALRM, handler);
//     while (true)
//     {
//     }
//     return 0;
// }

// void handler(int signum)
// {
//     cout << "进程:" << getpid() << "捕抓到: " << signum << endl;
//     while(true)
//     {}
// }

// int main()
// {
//     signal(3, handler);
//     sigset_t my_block;
//     sigemptyset(&my_block);
//     sigaddset(&my_block, 3);

//     struct sigaction act2;
//     act2.sa_handler = handler;
//     act2.sa_flags = 0;
//     act2.sa_mask = my_block;

//     sigaction(2, &act2, nullptr);

//     while(true)
//     {}

//     return 0;
// }

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
void handler(int sig)
{
    pid_t id;
    // 但实际上可能10个中有 6 个子进程退出了，非阻塞轮询（让父进程继续做自己的），读到 0 代表已经没有退出但是还没等到的子进程了
    while ((id = waitpid(-1, NULL, WNOHANG)) > 0)
    {
        printf("wait child success: %d\n", id);
    }
    printf("child is quit! %d\n", getpid());
}
int main()
{
    // signal(SIGCHLD, handler);
    signal(SIGCHLD, SIG_IGN);
    pid_t cid;
    if ((cid = fork()) == 0)
    { // child
        printf("child : %d\n", getpid()); // 用一个子进程模拟
        sleep(3);
        exit(1);
    }
    while (1)
    {
        printf("father proc is doing some thing!\n");
        sleep(1);
    }
    return 0;
}