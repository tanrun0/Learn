#include <iostream>
#include <memory>
#include "dict.hpp"      // 翻译的功能
#include "server.hpp" // 网络通信的功能

// 需求
// 1. 翻译系统，字符串当成英文单词，把英文单词翻译成为汉语
// 2. 基于文件来做

int main(int argc, char* argv[]) // 接收命令行参数
{
    if(argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " port" << std::endl;
        return 1;
    }
    uint16_t port = std::stoi(argv[1]);
    ENABLE_Screen_LOG_STRATEGY();
    Dict dict;
    dict.LoadDict();
    
    std::unique_ptr<Server> usvr = 
    std::make_unique<Server>(port, 
        [&dict](const std::string &word, InetAddr&cli)->std::string{
        return dict.Translate(word, cli);}); // 回调函数用 lambda 表达式传入

    usvr->Init();
    usvr->Start();
    return 0;
}