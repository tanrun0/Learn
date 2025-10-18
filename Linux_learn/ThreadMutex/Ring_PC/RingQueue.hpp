#include <semaphore.h>
#include <vector>
#include <string>
#include <pthread.h>

using namespace std;

template <typename T>
class RingQueue
{
public:
    RingQueue(int size)
        :_cap(size),
        _p_step(0),
        _c_step(0)
    {
        _ringqueue.resize(size);
        sem_init(&_empty_sem, 0, size);
        sem_init(&_noempty_sem, 0, 0);  // 初始时，没有非空位置
        pthread_mutex_init(&_mutex_p, nullptr);
        pthread_mutex_init(&_mutex_c, nullptr);
    }

    ~RingQueue() 
    {
        sem_destroy(&_empty_sem);
        sem_destroy(&_noempty_sem);
        pthread_mutex_destroy(&_mutex_p);
        pthread_mutex_destroy(&_mutex_c);
    }

    void Push(const T &data) 
    {
        // 1. 申请信号量
        sem_wait(&_empty_sem); // 如果失败就阻塞
        // 多生产之间 要加锁
        pthread_mutex_lock(&_mutex_p);
        // 2. 生产
        _ringqueue[_p_step] = data;
        // 3. 生产者位置改变（并维护环形队列）
        _p_step = (_p_step + 1) % _cap;
        // 4. 改变 _noempty_sem，通知消费者
        sem_post(&_noempty_sem);
        // 解锁
        pthread_mutex_unlock(&_mutex_p);
    }
    void Pop(T* data) 
    {
        // 1. 申请信号量
        sem_wait(&_noempty_sem); // 如果失败就阻塞
        // 多消费者之间 要加锁
        pthread_mutex_lock(&_mutex_c);
        // 2. 消费
        *data = _ringqueue[_c_step];
        // 3. 消费者位置改变（并维护环形队列）
        _c_step = (_c_step + 1) % _cap;
        // 4. 改变 _noempty_sem，通知生产者
        sem_post(&_empty_sem);
        // 解锁
        pthread_mutex_unlock(&_mutex_c);
    }

private:
    vector<T> _ringqueue;
    int _cap;
    sem_t _empty_sem; // 描述空位置
    sem_t _noempty_sem;

    int _p_step; // 生产者所在位置
    int _c_step;

    // 多生产，多消费需要加锁，维护生产者和生产者，消费者和消费者之间的互斥关系
    pthread_mutex_t _mutex_p;
    pthread_mutex_t _mutex_c;
};