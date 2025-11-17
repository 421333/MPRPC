#include <iostream>
#include "friend.pb.h"
#include "mprpcapplication.h"
#include "mprpcprovider.h"
#include <string>
#include "logger.h"

class FriendService : public fixbug::FriendServiceRpc // 使用在rpc发布端，rpc服务提供者
{
public:
    std::vector<std::string> GetFriendList(uint32_t userid)
    {
        std::cout << "doing local service :  GetFriendList" << std::endl;

        std::vector<std::string> friendList;
        friendList.push_back("wcong");
        friendList.push_back("wyx");
        friendList.push_back("cxl");
        friendList.push_back("gd");
        friendList.push_back("pt");
        friendList.push_back("bwc");
        return friendList;
    }

    // 重写基类的FriendServiceRpcRpc的虚函数
    virtual void GetFriendList(::google::protobuf::RpcController *controller,
                               const ::fixbug::GetFriendListRequest *request,
                               ::fixbug::GetFriendListResponse *response,
                               ::google::protobuf::Closure *done)
    {
        // 获取请求中的，函数调用参数
        uint32_t userid = request->userid();
        // 调用本地方法
        std::vector<std::string> friendList = GetFriendList(userid);
        // 返回响应结果
        response->mutable_result()->set_errcode(0);
        response->mutable_result()->set_errmsg("");
        for (std::string &name : friendList)
        {
            std::string *p = response->add_friendlist();
            *p = name;
        }
        // 回调
        done->Run();
    }
};

int main(int argc, char *argv[])
{
    // LOG_INFO("Mprpc application init...");
    // LOG_ERROR("%s:<%s:%d>", __FILE__, __FUNCTION__, __LINE__);
    // 调用框架的初始化操作
    MprpcApplication::Init(argc, argv);
    // 把FriendServiceRpc对象 发布到rpc节点上 provider是一个网络服务对象
    MprpcProvider provider;
    provider.NotifyService(new FriendService());
    // 启动一个rpc服务发布节点  Run以后，进程进入一个阻塞状态，等待远程的rpc调用请求
    provider.Run();
    return 0;
}