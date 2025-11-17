#pragma once
#include "google/protobuf/service.h"
#include <muduo/net/TcpServer.h>
#include <muduo/net/EventLoop.h>
#include <string>
#include <unordered_map>

class MprpcProvider
{
public:
    // 这里是框架提供给外部使用的，可以发布 rpc服务的接口
    void NotifyService(google::protobuf::Service *service);

    // 启动rpc服务器节点，开始提供rpc远程网络调用服务
    void Run();

private:
    void OnConnection(const muduo::net::TcpConnectionPtr conn);
    void OnMessage(const muduo::net::TcpConnectionPtr &conn, muduo::net::Buffer *data, muduo::Timestamp time);
    // Closure的回调操作，用于序列化rpc的响应和网络发送
    void SendRpcResponse(const muduo::net::TcpConnectionPtr &conn, google::protobuf::Message *response);

private:
    // std::unique_ptr<muduo::net::TcpServer> m_tcpServerPtr;
    // muduo::net::EventLoop* m_eventLoop;
    muduo::net::EventLoop m_eventLoop;

    // Service服务类型信息
    struct ServiceInfo
    {
        google::protobuf::Service *m_service;                                                    // 保存服务对象
        std::unordered_map<std::string, const google::protobuf::MethodDescriptor *> m_methodMap; // 保存服务方法
    };
    // 存储注册成功的服务对象和其服务方法的所有信息
    std::unordered_map<std::string, ServiceInfo> m_serviceMap;
};