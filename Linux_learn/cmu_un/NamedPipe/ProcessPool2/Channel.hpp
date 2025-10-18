#pragma once

#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

using namespace std;

#define ERR_EXIT(m)         \
    do                      \
    {                       \
        perror(m);          \
        exit(EXIT_FAILURE); \
    } while (0)

class Channel
{
public:
    Channel(string name, pid_t subid, int wfd)
        : _name(name), _subid(subid), _wfd(wfd)
    {}

    void Close()
    {
        int ret = close(_wfd);
        if (ret < 0)
            ERR_EXIT("close(_wfd)");
    }

    string Name()
    {
        return _name;
    }
    
    int Wfd()
    {
        return _wfd;
    }

    pid_t Subid()
    {
        return _subid;
    }
private:
    string _name;
    pid_t _subid;
    int _wfd;
};