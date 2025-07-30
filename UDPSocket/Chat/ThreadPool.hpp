#pragma once
#include "MyThread.hpp"
#include "Mylog.hpp"
#include <vector>
#include <queue>
#include "Task.hpp"
#include <mutex>
#include <condition_variable>

// 先不考虑单例模式
using namespace std;
using namespace tr;

template <typename T> // 任务类型
class ThreadPool
{
private:
    ThreadPool(int th_num = 3)
        : _th_num(th_num),
          _isrunning(false),
          _wait_thread(0)

    {
    }

    void HandlerTask() // 单个线程处理任务的方法
    {
        while (true)
        {
            LOG(LogLevel::DEBUG) << GetThreadName() << " is running";
            _mutex.lock();
            while (_tasks_queue.empty() && _isrunning) // 条件变量一定要注意虚假唤醒
            {
                _wait_thread++;
                // LOG(LogLevel::DEBUG) << GetThreadName() << " is waiting";
                _cond.wait(_mutex);
                // LOG(LogLevel::DEBUG) << GetThreadName() << " is waked";
                _wait_thread--; // 如果等待被唤醒(唤醒是由别的地方唤醒的)
            }
            // 如果还有任务就先不退
            if (_tasks_queue.empty() && !_isrunning)
            {
                _mutex.unlock(); // 尽早释放锁
                LOG(LogLevel::DEBUG) << GetThreadName() << " quit";
                break;
            }

            T t = _tasks_queue.front();
            _tasks_queue.pop();
            _mutex.unlock(); // 尽早释放锁
            LOG(LogLevel::DEBUG) << GetThreadName() << " 获得一个任务...";
            t(); // 处理任务
        }
    }

    void Start() // 启动线程池
    {
        if (!_isrunning)
        {
            LOG(LogLevel::DEBUG) << "启动线程池...";
            _isrunning = true;
            // 必须要先开空间（因为扩容不是线程安全的）
            // 1. 创建 Mythread 对象
            // 2. 启动线程（线程开始执行HandlerTask）
            // 3. vector扩容（移动现有线程对象，原来的迭代器失效）
            // 如果 3. 的时候有线程在执行 HandlerTask，则原 this 指针会失效（导致段错误）
            // 以上为个人理解
            _threads.reserve(_th_num);
            // lock_guard<mutex> lock(_mutex); 不能这样做，又是为什么呢？？？
            for (int i = 0; i < _th_num; i++)
            {
                // 用 HandlerTask（需要捕捉 this指针） 构造 Mythread 临时对象（隐式类型转换），
                _threads.emplace_back(
                    [this]()
                    {
                        HandlerTask();
                    });
            }
        }
        else
            LOG(LogLevel::DEBUG) << "线程池已经启动, 请勿重复启动...";
    }

    // 禁用拷贝和赋值
    ThreadPool<T> &operator=(const ThreadPool<T> &) = delete;
    ThreadPool(const ThreadPool<T> &) = delete;

public:
    static ThreadPool<T> *GetInstance()
    {
        if (_instance == nullptr)
        {
            _lock.lock();
            if (_instance == nullptr) // 双层 if 判断，只有一个线程能拿到锁进入这里，不会全部线程都通过这个判断
            {
                _instance = new ThreadPool<T>();
                _instance->Start(); // 启动线程池
                LOG(LogLevel::DEBUG) << " 创建线程池单例" ;
                return _instance;
            }
        }
        LOG(LogLevel::DEBUG) << " 获取线程池单例";
        return _instance;
    }

    void Stop() // 暂停（结束）线程池
    {
        lock_guard<mutex> lock(_mutex);
        if (!_isrunning)
            return;
        _isrunning = false;
        // 唤醒所有线程，让线程知道 _isrunning 已经为 false 了
        _cond.notify_all();
        LOG(LogLevel::INFO) << "线程池退出...";
    }

    void Wait() // 等待所有线程
    {
        for (auto &th : _threads)
        {
            // LOG(LogLevel::INFO) << th.GetName() << " 退出...";
            th.Join();
        }
    }

    void Enqueue(const T &task) // 入队任务
    {
        lock_guard<mutex> lock(_mutex);
        if (_isrunning)
        {
            _tasks_queue.push(task);
            // LOG(LogLevel::INFO) << "插入了一个任务";
            if (_wait_thread > 0)
                _cond.notify_one();
        }
    }

    ~ThreadPool()
    {
    }

private:
    bool _isrunning;
    queue<T> _tasks_queue;
    vector<Mythread> _threads;
    int _th_num; // 线程数量
    int _wait_thread;
    mutex _mutex; // 标准库的锁不用初始化
    condition_variable_any _cond;

    static ThreadPool<T> *_instance; // 静态成员实例
    static mutex _lock;
};

template <typename T>                              // 模板类静态成员初始化必须带 template <typename T>, 因为模版要实例化
ThreadPool<T> *ThreadPool<T>::_instance = nullptr; // 还要声明模版的作用域
template <typename T>
mutex ThreadPool<T>::_lock;