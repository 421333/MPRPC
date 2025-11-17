#include "mprpcchannel.h"
#include <string>
#include "rpcheader.pb.h"
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>
#include "mprpcapplication.h"
#include <unistd.h>
#include <sstream>
#include "zookeeperutil.h"

// header_size + service_name method_name args_size args
// 先获取service_name method_name args_size args，并填充到rpcHeader中，再将rpcHeader序列化，并把序列化后的长度作为header_size
void MprpcChannel::CallMethod(
    const google::protobuf::MethodDescriptor *method,
    google::protobuf::RpcController *controller,
    const google::protobuf::Message *request,
    google::protobuf::Message *response, google::protobuf::Closure *done)
{
    const google::protobuf::ServiceDescriptor *sd = method->service();
    std::string service_name = sd->name();    // 协议中的service_name
    std::string method_name = method->name(); // 协议中的method_name

    // 获取参数的序列化字符串长度 args_size
    std::string args_str;
    uint32_t args_size = 0;
    if (request->SerializeToString(&args_str))
    {
        // 序列化成功
        args_size = args_str.size();
    }
    else
    {
        // 序列化失败
        // std::cout << "serialize request error!" << std::endl;
        controller->SetFailed("serialize request error!");
        return;
    }

    // 定义rpc的请求的header
    mprpc::RpcHeader rpcHeader;
    rpcHeader.set_service_name(service_name);
    rpcHeader.set_method_name(method_name);
    rpcHeader.set_args_size(args_size);

    uint32_t header_size = 0;
    std::string rpc_header_str;
    if (rpcHeader.SerializeToString(&rpc_header_str))
    {
        header_size = rpc_header_str.size();
    }
    else
    {
        // std::cout << "serialize rpc header error!" << std::endl;
        controller->SetFailed("serialize rpc header error!");
        return;
    }

    // 组织待发送的rpc请求的字符串
    std::string send_rpc_str;
    send_rpc_str.insert(0, std::string((char *)(&header_size), 4)); // header_size
    send_rpc_str += rpc_header_str;                                 // rpcheader : service_name method_name args_size
    send_rpc_str += args_str;                                       // args

    // 打印调试信息
    std::cout << "=====================================================================" << std::endl;
    std::cout << "header_size:" << header_size << std::endl;
    std::cout << "rpc_header_str:" << rpc_header_str << std::endl;
    std::cout << "service_name:" << service_name << std::endl;
    std::cout << "method_name:" << method_name << std::endl;
    std::cout << "args_size:" << args_size << std::endl;
    std::cout << "args_str:" << args_str << std::endl;
    std::cout << "=====================================================================" << std::endl;

    // 使用tcp编程，完成rpc方法的远程调用
    int clientfd = socket(AF_INET, SOCK_STREAM, 0);
    if (-1 == clientfd)
    {
        // std::cout << "create socket failed!" << errno << std::endl;
        std::stringstream errText;
        errText << "create socket failed! errno:" << errno;
        controller->SetFailed(errText.str());
        return;
    }
    // 读取配置文件中的rpcserver信息
    // std::string ip = MprpcApplication::GetInstance().GetConfig().Load("rpcserver_ip");
    // uint16_t port = atoi(MprpcApplication::GetInstance().GetConfig().Load("rpcserver_port").c_str());
    // 在zk上查询服务的提供方的ip和port
    ZkClient zkCli;
    zkCli.Start();
    std::string method_path = "/" + service_name + "/" + method_name;
    std::string host_data = zkCli.GetData(method_path.c_str());
    if (host_data == "")
    {
        controller->SetFailed(method_path + "is not exist!");
        return;
    }
    int idx = host_data.find(":");
    if (idx == -1)
    {
        controller->SetFailed(method_path + "address is invalid!");
        return;
    }
    std::string ip = host_data.substr(0, idx);
    uint16_t port = atoi(host_data.substr(idx + 1, host_data.size() - idx).c_str());

    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(ip.c_str());

    if (-1 == connect(clientfd, (sockaddr *)&server_addr, sizeof(server_addr)))
    {
        // std::cout << "connect failed!" << errno << std::endl;
        std::stringstream errText;
        errText << "connect failed!" << errno;
        controller->SetFailed(errText.str());
        close(clientfd);
        return;
    }
    // 发送rpc请求
    if (-1 == send(clientfd, send_rpc_str.c_str(), send_rpc_str.size(), 0))
    {
        // std::cout << "send failed!" << errno << std::endl;
        std::stringstream errText;
        errText << "send failed!" << errno;
        controller->SetFailed(errText.str());
        close(clientfd);
        return;
    }
    // 接受rpc请求
    char recv_buff[1024] = {0};
    int recv_size = 0;
    if (-1 == (recv_size = recv(clientfd, recv_buff, 1024, 0)))
    {
        // std::cout << "recv failed!" << errno << std::endl;
        std::stringstream errText;
        errText << "recv failed!" << errno;
        controller->SetFailed(errText.str());
        close(clientfd);
        return;
    }
    // 反序列化rpc调用响应的数据
    // std::string response_str(recv_buff, 0, recv_size); //bug，recv_buff中遇到\0，后面的数据就存不下来了，导致反序列化失败
    // if (!response->ParseFromString(response_str))
    if (!response->ParseFromArray(recv_buff, recv_size))
    {
        // std::cout << "parse recv_buff failed!  recv_buff:" << recv_buff << std::endl;
        std::stringstream errText;
        errText << "parse recv_buff failed! recv_buff:" << recv_buff;
        controller->SetFailed(errText.str());
        close(clientfd);
        return;
    }
}