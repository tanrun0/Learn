#include <pthread.h>
#include <iostream>
#include <string>
#include <queue>

template <typename T>
class BlockQueue
{
private:
    bool Empty()
    {
        return blockqueue.size() == 0;
    }

    bool Full()
    {
        return blockqueue.size() == _cap;
    }

public:
    BlockQueue(int cap)
        : _prod_wait_num(0), _coms_wait_num(0), _cap(cap)
    {
        pthread_mutex_init(&_mutex, nullptr);
        pthread_cond_init(&_full_cond, nullptr);
        pthread_cond_init(&_empty_cond, nullptr);
    }

    ~BlockQueue()
    {
        pthread_mutex_destroy(&_mutex);
        pthread_cond_destroy(&_full_cond);
        pthread_cond_destroy(&_empty_cond);
    }

    void Push(const T &task)
    {
        pthread_mutex_lock(&_mutex);
        while (Full())
        {
            _prod_wait_num++;
            pthread_cond_wait(&_full_cond, &_mutex);
            _prod_wait_num--;
        }
        blockqueue.push(task); // 修改临界资源
        std::cout << "生产者: " << pthread_self() << " 生产了一个任务" << std::endl;
        if (_coms_wait_num > 0)
            pthread_cond_signal(&_empty_cond);
        pthread_mutex_unlock(&_mutex);
    }

    T Pop()
    {
        pthread_mutex_lock(&_mutex);
        // 等待
        while (Empty())
        {
            _coms_wait_num++;
            // 如果唤醒，就在临界区被唤醒，然后继续往下执行
            pthread_cond_wait(&_empty_cond, &_mutex);
            _coms_wait_num--;
        }
        T task = blockqueue.front();
        blockqueue.pop();
        std::cout << "消费者: " << pthread_self() << " 处理了一个任务" << std::endl;
        // 唤醒
        if (_prod_wait_num > 0)
            pthread_cond_signal(&_full_cond);
        pthread_mutex_unlock(&_mutex);
        return task;
    }

private:
    std::queue<T> blockqueue;
    pthread_mutex_t _mutex;
    pthread_cond_t _full_cond;
    pthread_cond_t _empty_cond;
    int _cap; // 设置容量上限

    int _prod_wait_num;
    int _coms_wait_num;
};