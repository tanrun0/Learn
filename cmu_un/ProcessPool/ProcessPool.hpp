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
                close(pipefd[1]); // 关闭写端
                // 子进程工作
                work(pipefd[0]); // 传入管道的读端
                exit(0);
            }

            // 父进程
            close(pipefd[0]);                           // 关闭读端
            Channels.emplace_back(pipefd[1], getpid()); // 添加一个信道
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

            // 等待管道对应的进程退出
            waitpid(c.SubId(), nullptr, 0);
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