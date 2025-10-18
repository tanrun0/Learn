#pragma once
#include <sstream>
#include <fstream>
#include <iostream>
#include <string>
#include <thread>
#include <mutex>
#include <memory>
#include <ctime>
#include <sys/types.h>
#include <unistd.h>
#include <filesystem> // C++17的文件库, 需要⾼版本编译器和-std=c++17

#define FILEPATH "/home/tr/code/Linux_learn/Netcal/"
#define FILENAME "log.txt"

namespace LogModule
{

    // 枚举类型，设置日志等级
    enum class LogLevel
    {
        DEBUG,
        INFO,
        WARNING,
        ERROR,
        FATAL
    };

    std::string Level2String(LogLevel loglevel)
    {
        switch (loglevel)
        {
        // C++11后枚举类有严格的作用域，这里要指明是LogLevel::
        case LogLevel::DEBUG:
            return "DEBUG";
        case LogLevel::INFO:
            return "INFO";
        case LogLevel::WARNING:
            return "WARNING";
        case LogLevel::ERROR:
            return "ERROR";
        case LogLevel::FATAL:
            return "FATAL";
        default:
            return "UNKNOWN";
        }
    }
    // 策略模式
    // 基类
    class LogStrategy
    {
    public:
        virtual ~LogStrategy() = default;
        virtual void SyncLog(std::string &message) = 0;
    };

    // 策略 1: 刷新到屏幕上
    class ScreenLogStrategy : public LogStrategy
    {
    public:
        void SyncLog(std::string &message) override
        {
            _mutex.lock();
            std::cerr << message << std::endl; // 打印到 cerr 上可以立即刷新
            _mutex.unlock();
        }
        ~ScreenLogStrategy()
        {
            // std::lock_guard<std::mutex> lock(_mutex); // RAII 的锁，在这里加锁，出了 {} 会自动解锁
            // std::cout << "~ScreenLogStrategy()" << '\n';
        }

    private:
        std::mutex _mutex; // 用 C++ 的锁对象
    };

    // 策略 2: 刷新到日志文件中
    class FileLogStrategy : public LogStrategy
    {
    public:
        FileLogStrategy(const std::string &logpath = "./", const std::string logname = "log.txt")
            : _logpath(logpath),
              _logname(logname)
        {
            if (std::filesystem::exists(_logpath))
                return;
            try
            {
                std::filesystem::create_directories(_logpath); // 如果抛异常抛的是：const std::exception 类型的
            }
            catch (const std::exception &e) // 用基类捕获所有异常
            {
                std::cerr << e.what() << '\n';
            }
        }
        void SyncLog(std::string &message) override
        {
            _mutex.lock();
            std::string logfile = _logpath + _logname;
            std::ofstream outfile(logfile, std::ios_base::out | std::ios_base::app); // 文件不存在会创建
            if (!outfile.is_open())
                return;
            outfile << message << '\n';
            _mutex.unlock();
        }

        ~FileLogStrategy()
        {
            // std::lock_guard<std::mutex> lock(_mutex);
            // std::cout << "~FileLogStrategy()" << '\n';
        }

    private:
        std::string _logpath;
        std::string _logname;
        std::mutex _mutex;
    };

    // 日志主体
    class Log
    {
    public:
        Log()
        {
            UseScreenLogStrategy(); // 默认使用策略 1
        }
        ~Log()
        {
        }

        void UseScreenLogStrategy()
        {
            _logstrategy = std::make_unique<ScreenLogStrategy>(); // 旧的 _logstrategy对象被销毁，创建新的替换
        }
        void UseFileLogStrategy()
        {
            _logstrategy = std::make_unique<FileLogStrategy>();
        }

        // 日志信息（内置类）
        // 为了后续实现 Mylog 的 operator() 重载的时候，返回临时变量
        // 然后利用临时变量的每行生命周期来实现 logmessage 的刷新
        class LogMessage
        {
        public:
            LogMessage(LogLevel type, std::string &filename, int line, Log& loger)
                : _level(type),
                  _pid(getpid()),
                  _filename(filename),
                  _time(GetTime()),
                  _line(line),
                  _loger(loger)
            {
                std::stringstream ss;
                ss  << "[" << _time << "]"
                    << "[" << Level2String(_level)  << "]"
                    << "[" << _pid  << "]"
                    << "[" << _filename  << "]"
                    << "[" << _line  << "] ";
                _loginfo = ss.str(); // 日志的左半部分
            }
            ~LogMessage() // 生命周期结束，刷新日志
            {
                if(_loger._logstrategy)
                    _loger._logstrategy->SyncLog(_loginfo);
            }
            std::string GetTime()
            {
                time_t tm = time(nullptr); // 时间戳
                struct tm curr;
                localtime_r(&tm, &curr); // 传入时间戳，会输出一个 struct tm 里面记录着时间
                char timebuffer[64]; // 用来保存格式化后的时间信息
                snprintf(timebuffer, sizeof(timebuffer), "%4d-%02d-%02d %02d:%02d:%02d",
                            curr.tm_year + 1900,
                            curr.tm_mon,
                            curr.tm_mday,
                            curr.tm_hour,
                            curr.tm_min,
                            curr.tm_sec);
                return timebuffer;
            }
            // 重载流插入，为了让 Log 能支持<<
            // 底层是将插入的日志的右半部分信息添加到 _loginfo
            template <typename T>
            LogMessage &operator<<(const T &info)
            {
                std::stringstream ss;
                ss << info; // 支持任何类型直接转换成 string
                _loginfo += ss.str();
                return *this;
            }

        private:
            LogLevel _level;
            pid_t _pid;
            std::string _filename;
            std::string _time;
            int _line;
            std::string _loginfo; // 整条日志信息
            Log &_loger; // 外部类对象，用来调用刷新
        };

        // Log 的仿函数，特意返回临时变量
        // 利用 RAII 的设计特点，创建一个LogMessage临时对象
        // 在构造的时候，准备好左半部分， 在 << 的时候准备好 右半部分，最后在该行结束时，生命周期结束，刷新日志
        LogMessage operator()(LogLevel level, std::string filename, int line)
        {
            return LogMessage(level, filename, line, *this);
        }

    private:
        std::unique_ptr<LogStrategy> _logstrategy;
    };

    Log logger; // 定义全局对象

    // 使⽤宏，可以进⾏代码插⼊，⽅便随时获取⽂件名和⾏号
    #define LOG(type) logger(type, __FILE__, __LINE__) // __FILE__  和 __LINE__ 可以自动获取文件名和行号
    // 提供选择使⽤何种日志策略的⽅法
    #define ENABLE_CONSOLE_LOG_STRATEGY() logger.UseScreenLogStrategy()
    #define ENABLE_FILE_LOG_STRATEGY() logger.UseFileLogStrategy()
}