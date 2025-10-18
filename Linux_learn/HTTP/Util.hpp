#pragma once
#include <string>
#include <iostream>
#include <fstream>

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

    // 读取Linux服务器中静态资源内容
    static bool ReadFileContent(const std::string &filename, std::string *out)
    {
        // // version1（当文本读，只适合读取文本文件）
        // std::ifstream in(filename); // 打开资源文件
        // if (!in.is_open())
        //     return false;
        // std::string line;
        // while (std::getline(in, line)) // getline会丢弃换行符
        //     *out += line + "\n";
        // in.close();

        // version2 （以二进制方式读）

        int filesize = FileSize(filename);
        if (filesize > 0)
        {
            std::ifstream in(filename);
            if (!in.is_open())
                return false;
            out->resize(filesize);
            in.read((char *)(out->c_str()), filesize);
            in.close();
        }
        else
        {
            return false;
        }
        return true;
    }

    static int FileSize(const std::string &filename)
    {
        std::ifstream in(filename, std::ios::binary);
        if (!in.is_open())
            return -1;
        in.seekg(0, in.end);
        int filesize = in.tellg();
        in.seekg(0, in.beg);
        in.close();
        return filesize;
    }
};
