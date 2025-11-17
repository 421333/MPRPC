#include <iostream>
#include "mprpcapplication.h"
#include "user.pb.h"
#include "mprpcchannel.h"
#include "mprpccontroller.h"
int main(int argc, char **argv)
{
    // 整个程序启动以后，想使用mprpc框架来享受rpc服务调用，一定要先调用框架的初始化函数（只初始化一次）
    MprpcApplication::Init(argc, argv);

    // !演示调用远程发布的rpc方法Login
    fixbug::UserServiceRpc_Stub stub(new MprpcChannel());

    // rpc方法的请求参数
    fixbug::LoginRequest request;
    request.set_name("zhang san");
    request.set_pwd("123456");

    // rpc方法的响应
    fixbug::LoginResponse response;
    // 发起rpc方法的调用 同步的rpc调用过程  RpcChannel::callMethod()
    stub.Login(nullptr, &request, &response, nullptr); // 转换到RpcChannel::callMethod() 方法，在callMethod上集中来做所有的rpc方法调用的参数序列化和网络发送
    // 一次rpc调用完成，读取响应的结果
    if (0 == response.result().errcode())
    {
        std::cout << "rpc login response success:" << response.success() << std::endl;
    }
    else
    {
        std::cout << "rpc login response error:" << response.result().errmsg() << std::endl;
    }

    // !演示调用远程发布的rpc方法Register
    // rpc方法的请求参数
    fixbug::RegisterRequest regRequest;
    regRequest.set_id(1);
    regRequest.set_name("mprpc");
    regRequest.set_pwd("666666");

    // rpc方法的响应
    fixbug::RegisterResponse regResponse;
    // 发起rpc方法的调用 同步的rpc调用过程  RpcChannel::callMethod()
    stub.Register(nullptr, &regRequest, &regResponse, nullptr); // 转换到RpcChannel::callMethod() 方法，在callMethod上集中来做所有的rpc方法调用的参数序列化和网络发送
    // 一次rpc调用完成，读取响应的结果
    if (0 == regResponse.result().errcode())
    {
        std::cout << "rpc register response success:" << regResponse.success() << std::endl;
    }
    else
    {
        std::cout << "rpc register response error:" << regResponse.result().errmsg() << std::endl;
    }
    return 0;
}