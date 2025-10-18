#pragma once

#include <string>
#include <iostream>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#define PATH "."
#define FILENAME "fifo"

using namespace std;

#define ERR_EXIT(m)         \
    do                      \
    {                       \
        perror(m);          \
        exit(EXIT_FAILURE); \
    } while (0)

class NamedPipe
{
public:
    NamedPipe(string path, string name)
        : _path(path), _name(name)
    {
        _fifoname = _path + "/" + _name;
        int m = mkfifo(_fifoname.c_str(), 0666);
        if (m < 0)
            ERR_EXIT("mkfifo");
        cout << "mkfifo " << _fifoname << "sucess" << endl;
    }

    ~NamedPipe()
    {
        int u = unlink(_fifoname.c_str());
        if (u < 0)
            ERR_EXIT("unlink");
        cout << "unlink " << _fifoname << "sucess" << endl;
    }

private:
    string _path;
    string _name;
    string _fifoname;
};

class Link // 服务端和用户端通过这个Link对象来进行对话
{
public:
    Link(const string& path, const string& name) // 这个构造只是为了把上面创建的命名管道的信息拿下来
        : _path(path), _name(name)
    {
        _fifoname = _path + "/" + _name;
        cout << "Link " << _fifoname << " -> sucess" << endl;
    }

    void LinkForWrite()
    {
        // 当命名管道创建好了以后，就当做普通文件一样访问
        _fd = open(_fifoname.c_str(), O_WRONLY | O_TRUNC);
        if (_fd < 0)
            ERR_EXIT("open");
        cout << "Now you can write something to server " << endl;
    }

    void LinkForRead()
    {
        _fd = open(_fifoname.c_str(), O_RDONLY);
        if (_fd < 0)
            ERR_EXIT("open");
        cout << "Now you can read from client " << endl;
    }

    void Write()
    {
        while (true)
        {
            string message;
            getline(cin, message);
            if(message == "quit")
            {
                break;
            }
            write(_fd, message.c_str(), message.size());
        }
    }

    void Read()
    {
        while (true)
        {
            char buffer[1024];
            int n = read(_fd, buffer, sizeof(buffer) - 1);
            buffer[n] = '\0';
            if (n > 0)
            {
                cout << buffer << endl;
            }
            else if (n == 0)
            {
                cout << "cilent quit... now server quit" << endl;
                exit(EXIT_SUCCESS);
            }
            else
            {
                ERR_EXIT("read");
            }
        }
    }

    void Close()
    {
        close(_fd);
    }

private:
    string _path;
    string _name;
    string _fifoname;
    int _fd;
};