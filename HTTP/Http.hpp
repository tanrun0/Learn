#pragma once
#include "Common.hpp"
#include <memory>
#include <sstream>
#include <unordered_map>

using namespace SocketModel;
using namespace LogModule;

const std::string space = " ";      // 空格分隔符
const std::string linesep = "\r\n"; // 行分隔符
const std::string headersep = ": "; // 请求报头中的分隔符

// 资源
const std::string webroot = "./wwwroot";
const std::string homepage = "homepage.html"; // 主页资源

// client -> server 发的 httprequest
class HttpRequest
{
public:
    HttpRequest()
    {
    }

    std::string Serialize()
    {
        return std::string(); // TODO 暂时不回消息
    }

    // 暂时认: reqstr是一个完整的http request string（但其实还需确定TCP收到的是否完整）
    bool DdSerialize(std::string &reqstr) // 收到请求字符串
    {
        // 反序列化: 填充结构成员
        // 1. 读取首行
        std::string reqline;
        Util::ReadOneLine(reqstr, &reqline, linesep);
        std::stringstream firstline(reqline);
        firstline >> _method >> _uri >> _httpversion;

        LOG(LogLevel::DEBUG) << "_method: " << _method;
        LOG(LogLevel::DEBUG) << "_uri: " << _uri;
        LOG(LogLevel::DEBUG) << "_version: " << _httpversion;

        // 将路径转换成 Linux服务器中对应的路径
        if(_uri == "/")
            // 访问首页
            _uri = webroot + _uri + homepage; // ./wwwroot/homepage.html
        else
            // 访问指定资源
            _uri = webroot + _uri;// ./wwwroot/a/b/c.html
        return true;
    }

    ~HttpRequest()
    {
    }

private:
    // 首行数据
    std::string _method;      // 请求方法
    std::string _uri;         // 请求目标
    std::string _httpversion; // http版本
    // 请求报头
    std::unordered_map<std::string, std::string> _headers;
    // 空行分割
    std::string _blankline;
    // 正文
    std::string _text;
};

class HttpResponse
{
public:
    HttpResponse()
    {
    }
    ~HttpResponse()
    {
    }

private:
    std::string _version; // http 版本
    int _code;            // 状态码
    std::string _desc;    // 状态描述

    std::unordered_map<std::string, std::string> _headers;
    std::string _blankline;
    std::string _text;

    // 其他属性（辅助作用）
    std::string _targetfile;
};
