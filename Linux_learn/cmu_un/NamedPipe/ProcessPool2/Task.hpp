#pragma once

#include <iostream>
#include <functional>
#include <vector>
#include <sys/types.h>
#include <cstdlib>
#include <unistd.h>
using namespace std;

#define ERR_EXIT(m)         \
    do                      \
    {                       \
        perror(m);          \
        exit(EXIT_FAILURE); \
    } while (0)

using task = function<void()>;

class Task
{
public:
    Task()
    {
        srand(time(nullptr));
        tasks.push_back([]()
                        { cout << "sub process[ " << getpid() << " ] 执⾏访问数据库的任务\n"
                               << endl; });

        tasks.push_back([]()
                        { cout << "sub process[ " << getpid() << " ] 执⾏ url 解析\n"
                               << endl; });

        tasks.push_back([]()
                        { cout << "sub process[ " << getpid() << " ] 执⾏加密任务\n"
                               << endl; });
    }

    int SelectTask()
    {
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

Task ts;
void work(int rfd)
{
    while(true)
    {
        int task_code;
        int n = read(rfd, &task_code, sizeof(task_code));
        if(n == sizeof(int))
            ts.Excute(task_code);
        else if(n == 0)
        {
            cout << "pid: " << getpid() << " quit..." << endl;
            break;
        }
        else
        {
            ERR_EXIT("read");
        }

    }
}