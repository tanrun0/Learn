#include <iostream>
#include <string>
#include <unistd.h>
#include <pthread.h>

using namespace std;
void *thread(void *num) // 要求返回值和参数类型都是 void*
{
    cout << "我是线程 " << *((int *)num) << " 我的ID是: " << pthread_self() << endl;
    
    sleep(5);
    cout << "线程 " << *((int *)num) << " 退出" << endl;
    
    return num;
}

int main()
{
    pthread_t threads_id[5]; 
    for (int i = 1; i <= 5; i++)
    {
        pthread_t thread_id;
        pthread_create(&threads_id[i - 1], nullptr, thread, (void *)&i);
        pthread_detach(threads_id[i - 1]); // 线程分离
        sleep(2);
    }
    void* ret = nullptr;

    // 一个个等
    // for(int i = 0; i <= 4; i++)
    // {
    //     pthread_join(threads_id[i], &ret);
    //     cout << "等到子线程" << *(int*)ret << endl;
    // }

    cout << "所有子线程都等到了，主线程退出" << endl;
    return 0;
}