#include "BlockQueue.hpp"
#include <vector>
#include <unistd.h>
#include <atomic>
#include "Task.hpp"

void* Prod(void* args)
{
    BlockQueue<task_t>* ptr = static_cast<BlockQueue<task_t>*>(args);
    while(true)
    {
        // sleep(1);
        ptr->Push(Download);
    }
    return nullptr;
}

void* Coms(void* args)
{
    BlockQueue<task_t>* ptr = static_cast<BlockQueue<task_t>*>(args);
    while(true)
    {
        task_t task = ptr->Pop(); // 获取任务
        // cout 输出也会有并发问题，暂时放在Pop里面
        task();
    }
    return nullptr;
}

int main()
{
    BlockQueue<int> super(3);

    // 单生产者，单消费者
    pthread_t p[1], c[1];
    pthread_create(&p[0], nullptr, Prod, &super); // 生成者
    pthread_create(&c[0], nullptr, Coms, &super); // 消费者

    pthread_join(p[0], nullptr);
    pthread_join(c[0], nullptr);


    // // 多生产者，多消费者
    // pthread_t p[2], c[2];
    // pthread_create(&p[0], nullptr, Prod, &super); // 生成者
    // pthread_create(&c[0], nullptr, Coms, &super); // 消费者
    // pthread_create(&p[1], nullptr, Prod, &super); // 生成者
    // pthread_create(&c[1], nullptr, Coms, &super); // 消费者

    // pthread_join(p[0], nullptr);
    // pthread_join(c[0], nullptr);
    // pthread_join(p[1], nullptr);
    // pthread_join(c[1], nullptr);
    return 0;
}