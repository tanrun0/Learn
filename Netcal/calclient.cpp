#include "Common.hpp"
#include "NetCal.hpp"
#include "Protocal.hpp"
#include "Server.hpp"

using namespace Log;
using namespace SocketModel;

void GetData(int *x, int *y, char *oper)
{
    std::cout << "please enter x: " << std::endl;
    std::cin >> *x;
    std::cout << "please enter y: " << std::endl;
    std::cin >> *y;
    std::cout << "please enter oper: " << std::endl;
    std::cin >> *oper;
}
int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        LOG(LogLevel::FATAL) << "Usage: " << argv[0] << " ip" << " port";
        exit(USAGE_ERR);
    }

    std::string server_ip = argv[1];
    uint16_t server_port = std::stoi(argv[2]);
    std::shared_ptr<Socket> client = std::make_unique<TcpSocket>();
    client->BuildClientTcpSocket();
    if (client->Connect(server_port, server_ip) != 0)
    {
        // 失败
        std::cerr << "connect error: " << strerror(errno) << std::endl;
        exit(CONNECT_ERR);
    }
    while (true)
    {
        int x, y;
        char oper;
        GetData(&x, &y, &oper);

        std::unique_ptr<Protocal> protocal = std::make_unique<Protocal>();
        // 数据要序列化 + 添加报头 好以后才能发过去
        std::string req_str = protocal->BuildRequest(x, y, oper);

        client->Send(req_str);

        std::string resp_buffer;
        Response resp;
        int res = protocal->GetResponse(client, resp_buffer, &resp);
        if (res == false)
            break;

        // 5. 显示结果
        resp.ShowResult();
    }
    client->Close();
    return 0;
}