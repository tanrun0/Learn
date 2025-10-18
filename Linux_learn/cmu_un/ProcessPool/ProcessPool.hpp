#pragma once

#include "Channel.hpp"
#include "Task.hpp"
#include <functional>
#include <vector>
#include <sys/types.h>
#include <sys/wait.h>
using work_t = function<void()>; // 包装 无参数无返回的函数的调用，使调用接口统一（至少名字上统一）

class ProcessPool
{
public:
    ProcessPool(int n) : _n(n)
    {
    }

    bool StartPool() // 启动进程池
    {
        for (int i = 0; i < _n; i++)
        {
            // 建立管道文件
            int pipefd[2] = {0};
            int ret1 = pipe(pipefd);
            if (ret1 < 0)
                return false;

            // 创建进程
            int subid = fork();
            if (subid < 0)
                return false;

            // 子进程和父进程各自处理，形成信道
            if (subid == 0)
            {
                // 子进程

                // close(pipefd[1]); // 有问题的：关闭写端：
                // 如果父进程已经有了其他信道的写端，则新建的子进程会把父进程已开的写端也拷贝下来
                // 这会导致后续 Close 的时候，虽然关闭了父进程指向对应的管道的写端
                // 但是，依然有子进程指向那个管道文件，导致 fd没有变 0 ，写端没有完全关闭。
                // 导致：子进程读不到 0 ， 就会一直阻塞住，就不会退出进程。
                // 解决方法：我们在关闭子进程写端时，要确保把进程下来的兄弟进程的写端给关闭了

                // 正确写法：
                for (auto &c : Channels) // 关闭历史所有写端
                    c.Close();
                
                close(pipefd[1]); // 关闭本次管道文件的写端
                // 子进程工作
                work(pipefd[0]); // 传入管道的读端
                exit(0);
            }

            // 父进程
            close(pipefd[0]);                           // 关闭读端
            Channels.emplace_back(pipefd[1], subid); // 添加一个信道
        }
        return true;
    }

    void AllocTask(int task_nums) // 分发任务
    {
        // 用轮询的方式发
        int who = 0;
        while (task_nums--)
        {
            int task_code = tm.SelectTask();
            Channel &cur = Channels[who++];
            who %= _n;
            cur.cend(task_code);
            std::cout << "send " << task_code << " to " << cur.Name() << ", 任务还剩: " << task_nums << std::endl;
            sleep(1);
        }
    }

    void CleanPool() // 关闭进程池
    {
        for (auto &c : Channels)
        {
            // 关闭管道对应的文件描述符
            c.Close();
            cout << "关闭: " << c.Name() << endl;

            // 等待管道对应的进程退出
            pid_t rid = waitpid(c.SubId(), nullptr, 0);
            cout << "子进程: " << rid << " 等待成功" << endl;
        }
    }

    void PrintPool() // 打印进程池信息
    {
        for (int i = 0; i < _n; i++)
        {
            cout << "进程 " << i << ": " << Channels[i].Name() << endl;
        }
    }

private:
    vector<Channel> Channels; // 用 vector 组织管道
    size_t _n;                // 进程个数
};