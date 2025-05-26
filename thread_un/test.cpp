#include <iostream>
#include <string>
#include <unistd.h>
#include <pthread.h>

using namespace std;
void *thread(void *num) // 要求返回值和参数类型都是 void*
{
    cout << "我是线程 " << *((int *)num) << " 我的ID是: " << pthread_self() << endl;
    int cnt = 3;
    while (cnt--)
    {
        cout << "执行打印任务" << cnt << endl;
        sleep(1);
    }
    cout << "线程执行完毕" << endl;
    return nullptr;
    // pthread_exit(nullptr); ???
}

int main()
{
    int i = 1;
    pthread_t thread_id;
    pthread_create(&thread_id, nullptr, thread, (void *)&i);
    // while(true)
    // {}
    void *ret = nullptr;           // 返回值是一个 void*
    pthread_join(thread_id, &ret); // 用 ret接受，就是传一个 void** 指针
    return 0;
}