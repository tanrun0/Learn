// 线程交替打印
#include <string>
#include <mutex>
#include <iostream>
#include <thread>
#include <condition_variable>

using namespace std;

condition_variable _cond;
mutex _mutex;
bool turn = 0;

void T1(string name)
{
    while (true)
    {
        unique_lock<mutex> lock(_mutex); // 用 lock 来管理，但是 lock 还是锁
        _cond.wait(lock, []{return turn == 0;}); // 为真是继续执行（不满足条件要等待）
        cout << "我是" << name << endl;
        turn = 1;
        lock.unlock();  // 提前释放锁（先解锁，再通知）
        _cond.notify_one(); // 然后才唤醒
    }
}

void T2(string name)
{
    while (true)
    {
        unique_lock<mutex> lock(_mutex);
        _cond.wait(lock, []{return turn == 1;});
        cout << "我是" << name << endl;
        turn = 0;
        lock.unlock();
        _cond.notify_one();
    }
}

int main()
{
    thread t1(T1, "线程 1");
    thread t2(T2, "线程 2");
    t1.join();
    t2.join();
    return 0;
}