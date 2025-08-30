#pragma once
#include <memory>
#include <sstream>
#include <unordered_map>
#include "TcpServer.hpp"
#include "Common.hpp"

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
    bool DeSerialize(std::string &reqstr) // 收到请求字符串
    {
        // 一，处理报头的反序列化
        // 1. 读取首行
        std::string reqline;
        Util::ReadOneLine(reqstr, &reqline, linesep);
        std::stringstream firstline(reqline);
        firstline >> _method >> _uri >> _httpversion;

        LOG(LogLevel::DEBUG) << "_method: " << _method;
        LOG(LogLevel::DEBUG) << "_uri: " << _uri;
        LOG(LogLevel::DEBUG) << "_version: " << _httpversion;

        // 将路径转换成 Linux服务器中对应的路径
        if (_uri == "/")
            // 访问首页
            _uri = webroot + _uri + homepage; // ./wwwroot/homepage.html
        else
            // 访问指定资源
            _uri = webroot + _uri; // ./wwwroot/a/b/c.html
        return true;
    }

    std::string Uri() { return _uri; }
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

// server -> client
class HttpResponse
{
public:
    HttpResponse() : _blankline(linesep)
    {
    }

    // http序列化不依赖第三方库，只是按格式把字符串拼接好
    std::string Serialize()
    {
        std::string status_line = _httpversion + space + std::to_string(_code) + space + _desc + _blankline;
        std::string resp_header;
        for (auto &header : _headers)
        {
            std::string line = header.first + headersep + header.second + linesep;
            resp_header += line;
        }

        return status_line + resp_header + _blankline + _text;
    }

    // 响应头要补全信息，浏览器才能识别
    bool MakeResponse()
    {
        // 设置 HTTP 版本和默认状态码
        _httpversion = "HTTP/1.1";
        _code = 200;
        _desc = "OK";
        bool res = Util::ReadFileContent(_targetfile, &_text);
        if (!res)
        {
            _code = 404;
            _desc = "Not Found";
            _text = "<h1>404 Not Found</h1>";
            return false;
        }
        // 可以补充 Content-Type
        _headers["Content-Type"] = "text/html; charset=utf-8";
        return true;
    }
    bool Deserialize(std::string &reqstr)
    {
        // TODO
        return true;
    }
    void SetTargetFile(const std::string &target)
    {
        _targetfile = target;
    }
    ~HttpResponse()
    {
    }

private:
    std::string _httpversion; // http 版本
    int _code;                // 状态码
    std::string _desc;        // 状态描述

    std::unordered_map<std::string, std::string> _headers;
    std::string _blankline;
    std::string _text;

    // 其他属性（辅助作用）
    std::string _targetfile;
};

class Http
{
public:
    Http(uint16_t port)
        : tsvrp(std::make_unique<TcpServer>(port))
    {
    }
    ~Http() {}
    void HandlerRequest(std::shared_ptr<Socket> &sock, InetAddr &client)
    {
        std::string httpreqstr;
        int n = sock->Recv(&httpreqstr);
        LOG(LogLevel::INFO) << "Recv bytes: " << n;
        if (n > 0)
        {
            // 对报文完整性进行检查 -- 缺
            HttpRequest request;
            request.DeSerialize(httpreqstr);
            HttpResponse response;
            response.SetTargetFile(request.Uri());
            response.MakeResponse();

            // 结果发回
            std::string resp_str = response.Serialize();
            sock->Send(resp_str); // 发回去浏览器会自动处理了，不需要我们写客户端
        }
    }

    void Start()
    {
        tsvrp->Start([this](std::shared_ptr<Socket> &sock, InetAddr &client)
                     { this->HandlerRequest(sock, client); });
    }

private:
    std::unique_ptr<TcpServer> tsvrp; // Http底层基于TCP实现，tsvrp是服务器
};