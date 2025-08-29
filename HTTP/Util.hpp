#pragma once
#include <string>
#include <iostream>

// 用来提前写好一些好的接口，方便直接调用获取结果
class Util
{
public:
    static bool ReadOneLine(std::string &reqstr, std::string *out, const std::string &sep)
    {
        auto pos = reqstr.find(sep);
        if (pos == std::string::npos)
            return false;
        *out = reqstr.substr(0, pos);
        reqstr.erase(0, pos + sep.size());
        return true;
    }
};
