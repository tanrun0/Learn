#pragma once

#include <iostream>
#include <functional>
#include <vector>
using namespace std;

using task = function<void()>;

// 设置 3 个任务。
// 每次发任务，随机从以下三个任务里面选择
class TaskManager
{
public:
    TaskManager()
    {
        tasks.push_back([]()
                        { cout << "sub process[" << getpid() << " ] 执⾏访问数据库的任务\n"
                               << endl; });

        tasks.push_back([]()
                        { cout << "sub process[" << getpid() << " ] 执⾏ url 解析\n"
                               << endl; });

        tasks.push_back([]()
                        { cout << "sub process[" << getpid() << " ] 执⾏加密任务\n"
                               << endl; });
    }

    int SelectTask()
    {
        srand(time(nullptr));
        return rand() % tasks.size();
    }

    void Excute(int task_code) // 执行任务
    {
        if (task_code >= tasks.size() || task_code < 0)
            printf("任务码错误");
        tasks[task_code](); // 调用对应的任务
    }

private:
    vector<task> tasks;
};

TaskManager tm;

void work(pid_t rfd) // 子进程执行任务码对应的任务（对于每一个子进程而言，对应的 task_code 在他对应的管道文件里面
{
    while (true)
    {
        int task_code;
        int n = read(rfd, &task_code, sizeof(task_code));
        if (n == sizeof(int)) // 代表该进程的管道文件里面有任务
        {
            tm.Excute(task_code);
        }
        else if (n == 0)
        {
            std::cout << "pid: " << getpid() << " quit..." << std::endl;
            break;
        }
        else
        {
            // 当管道文件没有数据（读取错误），且写端没有关的时候，阻塞住
        }
    }
}