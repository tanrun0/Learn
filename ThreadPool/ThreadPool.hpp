#pragma once
#include "MyThread.hpp"
#include "Mylog.hpp"
#include <vector>
#include <queue>
#include "Task.hpp"

// 先不考虑单例模式 
using namespace std;
using tr::Mythread;
class ThreadPool
{
public:

    ThreadPool(int th_num)
        :_th_num(th_num)
    {}

    ~ThreadPool()
    {}

    void HandlerTask()     // 单个线程处理任务的方法
    {
        while(true)
        {
            
        }
    }


    void Start() // 启动线程池
    {
        for(int i = 0; i < _th_num; i++)
        {
            // 用 HandlerTask（需要捕捉 this指针） 构造 Mythread 临时对象（隐式类型转换），
            _threads.emplace_back(
                [this](){
                    HandlerTask();
                }
            );
        }
    }


    void Stop() // 暂停线程池
    {}

    void Wait() // 等待所有线程
    {}

    void Destroy() // 销毁线程池
    {}

private:

    queue<task_t> _tasks;
    vector<tr::Mythread*> _threads;
    int _th_num; // 线程数量
    

};