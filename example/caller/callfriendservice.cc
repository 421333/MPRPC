#include <iostream>
#include "mprpcapplication.h"
#include "friend.pb.h"
#include "mprpcchannel.h"
#include "mprpccontroller.h"
int main(int argc, char **argv)
{
    // 整个程序启动以后，想使用mprpc框架来享受rpc服务调用，一定要先调用框架的初始化函数（只初始化一次）
    MprpcApplication::Init(argc, argv);

    // !演示调用远程发布的rpc方法 GetFriendList
    fixbug::FriendServiceRpc_Stub stub(new MprpcChannel());

    // rpc方法的请求参数
    fixbug::GetFriendListRequest request;
    request.set_userid(1);

    // rpc方法的响应
    fixbug::GetFriendListResponse response;

    // 发起rpc方法的调用 同步的rpc调用过程  RpcChannel::callMethod()  这个调用 不一定成功， 可以配合controller来使用
    MprpcController controller;
    stub.GetFriendList(&controller, &request, &response, nullptr); // 转换到RpcChannel::callMethod() 方法，在callMethod上集中来做所有的rpc方法调用的参数序列化和网络发送
    // 一次rpc调用完成，读取响应的结果
    if (controller.Failed())
    {
        std::cout << controller.ErrorText() << std::endl;
    }
    else
    {
        if (0 == response.result().errcode())
        {
            std::cout << "rpc get friend list response success!" << std::endl;
            int size = response.friendlist_size();
            for (int i = 0; i < size; i++)
            {
                std::cout << "index:" << (i + 1) << " name:" << response.friendlist(i) << std::endl;
            }
        }
        else
        {
            std::cout << "rpc get friend list response error:" << response.result().errmsg() << std::endl;
        }
    }

    return 0;
}