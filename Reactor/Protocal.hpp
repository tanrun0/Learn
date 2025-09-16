// 协议
// 使用 json 来实现序列化和反序列化的转换
#pragma once
#include <stdio.h>
#include <functional>
#include <jsoncpp/json/json.h>
#include "Socket.hpp"

// client -> server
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

    void DeSerialize(std::string &s)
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

// server -> client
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
    void ShowResult()
    {
        std::cout << _result << "[" << _exitcode << "]" << std::endl;
    }

private:
    int _result;
    int _exitcode; // 退出码，用来标识错误
};

// 协议(基于TCP的)需要解决两个问题：
// 1. request和response必须得有序列化和反序列化功能
// 2. 你必须保证，读取的时候，读到完整的请求(UDP的话不用考虑这个)

const std::string sep = "\r\n"; // 添加分隔符，用来辅助判断是否是单个完整的报文
using func_t = std::function<Response(Request &req)>; // “计算器业务”模块
using namespace SocketModel;

class Protocal
{
public:
    Protocal(){}
    Protocal(func_t func)
        : _func(func)
    {
    }

    std::string Encode(const std::string &s) // 添加 分隔符和长度
    {
        std::string len = std::to_string(s.size());
        return len + sep + s + sep; // 应用层封装报头，len 是有效信息的长度
    }

    bool Decode(std::string &buffer, std::string *package)
    {
        // 返回值表示：是否是单个完整报文，package 输出型参数，得到"去头去尾"的有效报文
        ssize_t pos = buffer.find(sep);
        if (pos == std::string::npos) // 没找到
            return false;
        std::string strlen = buffer.substr(0, pos); // 获得分隔符前面的长度信息
        int package_len = std::stoi(strlen);
        int target_len = strlen.size() + package_len + sep.size() * 2;
        if (buffer.size() < target_len)
            return false;
        // 到这里一定有至少一个完整报文
        *package = buffer.substr(pos + sep.size(), package_len);
        buffer.erase(0, target_len); // 把该条报文删除
        return true;
    }

    // server 收到请求以后处理请求
    void GetRequest(std::shared_ptr<Socket> &serversock, InetAddr &client)
    {
        std::string buffer;
        while (true) // 长服务
        {
            int n = serversock->Recv(&buffer);
            if (n > 0)
            {
                // 1. 获取报文，并判断是否是完整的
                std::string json_package;
                bool ret = Decode(buffer, &json_package);
                if (!ret)
                    continue;

                // 一定拿到了一个完整报文
                // 2. 反序列化，得到结构化数据 req
                Request req;
                req.DeSerialize(json_package);

                // 3. 计算器业务
                Response resp = _func(req);

                // 4. 序列化
                std::string json_result = resp.Serialize();

                // 5. 添加自定义长度
                std::string send_str = Encode(json_result); // 携带长度的应答报文了"len\r\n{result:XXX, code:XX}\r\n"

                // 6. 发回去
                serversock->Send(send_str);
            }
            else if (n == 0)
            {
                LOG(LogLevel::INFO) << "client:" << client.StringAddr() << "Quit!";
                break;
            }
            else
            {
                LOG(LogLevel::WARNING) << "client:" << client.StringAddr() << ", recv error";
                break;
            }
        }
    }

    bool GetResponse(std::shared_ptr<Socket> &clientsock, std::string &resp_buff, Response *resp)
    {
                // 面向字节流,你怎么保证，你的client读到的 一个网络字符串，就一定是一个完整的请求呢？？
        while (true)
        {
            int n = clientsock->Recv(&resp_buff);
            if (n > 0)
            {
                // 成功
                std::string json_package;
                // 1. 解析报文，提取完整的json请求，如果不完整，就让服务器继续读取
                // bool ret = Decode(resp_buff, &json_package);
                // if (!ret)
                //     continue;

                while (Decode(resp_buff, &json_package))
                {
                    // 2. 走到这里，我能保证，我一定拿到了一个完整的应答json报文
                    // 2. 反序列化
                    resp->DeSerialize(json_package);
                }
                return true;
            }
            else if (n == 0)
            {
                std::cout << "server quit " << std::endl;
                return false;
            }
            else
            {
                std::cout << "recv error" << std::endl;
                return false;
            }
        }
    }

    std::string BuildRequest(int x, int y, char oper)
    {
        // 1. 构建一个完整的请求
        Request req(x, y, oper);

        // 2. 序列化
        std::string json_req = req.Serialize();

        // 3. 添加长度报头
        return Encode(json_req);
    }
    ~Protocal() {}

private:
    func_t _func;
};