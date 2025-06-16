#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include "mylog.hpp"
#include "InetAddr.hpp"

using namespace tr;

const std::string dictpath = "./dictionary.txt";
const std::string sep = ": ";

// 1. 载入字典
// 2. 实现字典的回调函数，提供翻译功能
class Dict
{
public:
    //
    Dict(const std::string &path = dictpath)
        : _dict_path(path)
    {
    }

    bool LoadDict() // 载入字典
    {
        std::ifstream in(_dict_path);
        if (!in.is_open())
        {
            LOG(LogLevel::DEBUG) << "打开字典: " << _dict_path << " 错误";
            return false;
        }
        std::string line;
        while (std::getline(in, line))
        {
            // "apple: 苹果"
            auto pos = line.find(sep); // string 的 find 返回的是下标
            if (pos == std::string::npos)
            {
                LOG(LogLevel::WARNING) << "解析: " << line << " 失败";
                continue;
            }
            std::string english = line.substr(0, pos);
            std::string chinese = line.substr(pos + sep.size()); // 默认到末尾
            if (english.empty() || chinese.empty())
            {
                LOG(LogLevel::WARNING) << "没有有效内容: " << line;
                continue;
            }

            _dict.insert(std::make_pair(english, chinese));
            LOG(LogLevel::DEBUG) << "加载: " << line;
        }

        in.close();
        return true;
    }

    std::string Translate(const std::string &word, InetAddr &client) // 翻译功能
    {
        auto iter = _dict.find(word);
        if (iter == _dict.end())
        {
            LOG(LogLevel::DEBUG) << "进入到了翻译模块, [" << client.Ip() << " : " << client.Port() << "]# " << word << "->None";
            return "None";
        }
        // 显式内容是谁发的
        LOG(LogLevel::DEBUG) << "进入到了翻译模块, [" << client.Ip() << " : " << client.Port() << "]# " << word << "->" << iter->second;
        return iter->second;
    }

private:
    std::string _dict_path;
    std::unordered_map<std::string, std::string> _dict;
};