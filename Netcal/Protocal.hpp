// 协议
// 使用 json 来实现序列化和反序列化的转换
#include <stdio.h>
#include <functional>
#include <jsoncpp/json/json.h>

class Request
{
public:
    Request() {}
    Request(int x, int y, char oper)
        : _x(x), _y(y), _oper(oper)
    {
    }

    std::string Serialize() // 序列化
    {
        // 把数据存入 Json::Value
        Json::Value root;
        root["x"] = _x;
        root["y"] = _y;
        root["oper"] = _oper;

        Json::FastWriter writer;
        std::string s = writer.write(root);
        return s;
    }

    void DeSerialize(std::string s)
    {
        Json::Value root;
        Json::Reader reader;
        if (reader.parse(s, root)) // 反序列化后的结果在root里面
        {
            _x = root["x"].asInt();
            _y = root["y"].asInt();
            _oper = root["oper"].asInt(); // 因为字符串本质也是 ASCII ，后续用char接收也可以隐式类型转换得到
        }
    }

    int X() { return _x; }
    int Y() { return _y; }
    char Oper() { return _oper; }

private:
    int _x;
    int _y;
    char _oper;
};

class Response
{
public:
    Response() {}
    Response(int result, int exitcode) // 这两个数据通过调用 cal业务得到
        : _result(result), _exitcode(exitcode)
    {
    }

    std::string Serialize()
    {
        Json::Value root;
        root["result"] = _result;
        root["exitcode"] = _exitcode;
        Json::FastWriter writer;
        std::string s = writer.write(root);
        return s;
    }

    void DeSerialize(std::string s)
    {
        Json::Value root;
        Json::Reader reader;
        if (reader.parse(s, root))
        {
            _result = root["result"].asInt();
            _exitcode = root["exitcode"].asInt();
        }
    }
    // 分别设置的方法
    void SetResult(int result) { _result = result; }
    void SetCode(int exitcode) { _exitcode = exitcode; }

private:
    int _result;
    int _exitcode; // 退出码，用来标识错误
};

// 协议(基于TCP的)需要解决两个问题：
// 1. request和response必须得有序列化和反序列化功能
// 2. 你必须保证，读取的时候，读到完整的请求(UDP的话不用考虑这个)

const std::string sep = "\r\n"; // 添加分隔符，用来辅助判断是否是单个完整的报文

using func_t = std::function<Response(Request &req)>; // “计算器业务”模块

class Protocal
{
public:
    Protocal(func_t func)
        : _func(func)
    {
    }

    std::string Encode(std::string s) // 添加 分隔符和长度
    {
    }

    std::string Decode(std::string s)
    {
    }

    // 运行服务
    void GetRequest()
    {
        while (true) // 长服务
        {

        }
    }

    ~Protocal() {}

private:
    func_t _func;
};