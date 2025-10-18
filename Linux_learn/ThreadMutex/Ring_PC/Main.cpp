#include "RingQueue.hpp"
#include <iostream>
#include <unistd.h>

int num = 1;

void* Pro(void* args)
{
    RingQueue<int>* p = static_cast<RingQueue<int>*>(args);
    while(true)
    {
        // sleep(2);
        p->Push(num);
        cout << "生产了一个任务: " << num <<endl;
        num++;
    }
}

void* Com(void* args)
{
    RingQueue<int>* p = static_cast<RingQueue<int>*>(args);
    while(true)
    {
        sleep(2);
        int ret;
        p->Pop(&ret);
        cout << "消费了一个任务: " << ret << endl;
    }
}


int main()
{
    int num = 0;
    RingQueue<int> super(5);
    // 单生产，单消费
    // pthread_t p[1], c[1];

    // pthread_create(&p[0], nullptr, Pro, &super);
    // pthread_create(&c[0], nullptr, Com, &super);

    // pthread_join(p[0], nullptr);
    // pthread_join(c[0], nullptr);

    // 多多
    pthread_t p[3], c[2];

    pthread_create(&p[0], nullptr, Pro, &super);
    pthread_create(&p[1], nullptr, Pro, &super);
    pthread_create(&p[2], nullptr, Pro, &super);
    pthread_create(&c[0], nullptr, Com, &super);
    pthread_create(&c[1], nullptr, Com, &super);

    pthread_join(p[0], nullptr);
    pthread_join(p[1], nullptr);
    pthread_join(p[2], nullptr);
    pthread_join(c[0], nullptr);
    pthread_join(c[1], nullptr);
}