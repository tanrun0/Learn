#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <iostream>
#include <vector>
#include "MyMutex.hpp"

int tickets = 1000; // 总用一千张票
// pthread_mutex_t mutex = PTHREAD_ADAPTIVE_MUTEX_INITIALIZER_NP;

Mutex mutex;


void *buyticket(void *args)
{
    std::string name = static_cast<char *>(args);
    while (true)
    {
        // pthread_mutex_lock(&mutex);
        mutex.Lock();
        if (tickets > 0)
        {
            std::cout << name << " buy ticket: " << tickets-- << std::endl;
            mutex.Unlock();
            // pthread_mutex_unlock(&mutex);
        }
        else
        {
            // pthread_mutex_unlock(&mutex);
            mutex.Unlock();
            break;
        }
    }
    return nullptr;
}

int main()
{
    pthread_t threads[5];
    for (int i = 1; i <= 5; i++)
    {
        char name[64];
        snprintf(name, sizeof(name), "thread-%d", i);
        pthread_create(&threads[i - 1], nullptr, buyticket, name);
    }
    for (int i = 1; i <= 5; i++)
    {
        pthread_join(threads[i - 1], nullptr);
    }
    return 0;
}