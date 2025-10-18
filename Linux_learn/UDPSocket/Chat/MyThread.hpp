#pragma once
#include <iostream>
#include <pthread.h>
#include <functional>
#include <stdlib.h>
#include <string>

namespace tr
{
    int cnt = 1; // 设计一个计数器
    class Mythread
    {
    private:
        static void *start_routine(void *obj) // obj 是 this指针
        {
            Mythread *self = static_cast<Mythread *>(obj); 
            // 在这里往线程局部存储存入_name，以便在类外能够获取
            pthread_setname_np(self->_tid, self->_name.c_str());
            self->_func(); // 回调
            return nullptr;
        }

    public:
        using func_t = std::function<void()>; // 接受一个无参无返回值的函数的回调

        Mythread(func_t func, bool enablejoin = true) // 构造函数是在主线程执行的
            : _enablejoin(enablejoin), _running(true), _func(func)
        {
            int ret = pthread_create(&_tid, nullptr, start_routine, this);
            if (ret != 0)
            {
                perror("pthread_create");
                exit(EXIT_FAILURE);
            }
            else
            {
                _name = "thread " + std::to_string(cnt++);
                std::cout << _name << "创建成功" << std::endl;
            }
            if (!_enablejoin)
            {
                pthread_detach(_tid);
            }
        }

        void Detach()
        {
            if (_enablejoin)
            {
                pthread_detach(_tid);
            }
            _enablejoin = false;
        }

        void Cancel()
        {
            if (_running)
            {
                pthread_cancel(_tid);
            }
            _running = false;
            _enablejoin = false;
        }

        void Join() // 只能 join 自己
        {
            if (_enablejoin)
            {
                int ret = pthread_join(_tid, nullptr);
                if (ret != 0)
                {
                    perror("pthread_join");
                    exit(EXIT_FAILURE);
                }
                else
                {
                    std::cout << _name << "被成功join" << std::endl;
                }
            }
            else
            {
                std::cout << _name << "已经分离, 不能被join" << std::endl;
            }
        }

        std::string GetName()
        {
            return _name;
        }

        ~Mythread()
        {
        }

        pthread_t PID()
        {
            return _tid;
        }
    private:
        pthread_t _tid; // 用户线程 ID
        bool _enablejoin;
        bool _running;
        std::string _name;
        func_t _func; // 该线程要执行的函数
    };
}

std::string GetThreadName()
{
    char name[32];
    pthread_getname_np(pthread_self(), name, sizeof(name));
    return name;
}