#pragma once

#include <vector>
#include <sys/types.h>
#include <sys/wait.h>
#include "Channel.hpp"
#include "Task.hpp"
class ProcessPool
{
public:
    void Start(int nums)
    {
        _n = nums;
        for (int i = 0; i < nums; i++)
        {
            // 创建命名管道文件
            string tp_name = "tp" + to_string(i + 1);
            int ret = mkfifo(tp_name.c_str(), 0666);

            // 创建进程
            int subid = fork();
            if (subid == 0)
            {
                // 关闭继承的历史上父进程管理的管道文件的读端
                for(auto c:Channels)
                {
                    c.Close();
                }
                // 子进程
                int rfd = open(tp_name.c_str(), O_RDONLY);
                work(rfd);
                // 退出工作了就直接退出
                exit(0);
            }

            // 父进程
            int wfd = open(tp_name.c_str(),  O_WRONLY | O_TRUNC);
            if (wfd < 0)
                ERR_EXIT("open");
            Channels.emplace_back(tp_name, subid, wfd);
        }
    }

    void Destroy()
    {
        for (auto &c : Channels)
        {
            cout << "关闭命名管道: " << c.Name() << endl;
            c.Close();

            cout << "子进程: " << c.Subid() << " 退出" << endl;
            waitpid(c.Subid(), nullptr, 0);
                        // 删除命名管道文件
            unlink(c.Name().c_str());
        }


    }

    void PrintChannels()
    {
        for (auto &c : Channels)
            cout << c.Name() << ": "<< c.Subid() << endl;
    }

    void AllocTasks(int tasks_nums)
    {
        int cnt = 0;
        while(tasks_nums--)
        {
            int task_code = ts.SelectTask();
            int n = write(Channels[cnt++].Wfd(), &task_code, sizeof(task_code));
            if (n < 0)
                ERR_EXIT("write");
            cnt %= Channels.size();
            sleep(1); // 这里必须sleep一下，等子进程执行以下任务，不然会输出混乱
        }
    }

private:
    vector<Channel> Channels;
    int _n;
};
