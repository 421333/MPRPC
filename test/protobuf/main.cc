
#include <iostream>
#include <string>
#include "test.pb.h"
using namespace fixbug;

int func()
{
    // 封装了 Login请求的数据
    LoginRequest req;
    req.set_name("zhang san");
    req.set_pwd("123456");

    // 对象序列化->char*
    std::string send_str;
    if (req.SerializeToString(&send_str))
    {
        std::cout << send_str.c_str() << std::endl;
    }

    // 从send_str反序列化一个对象
    LoginRequest req2;
    if (req2.ParseFromString(send_str))
    {
        std::cout << req2.name() << std::endl;
        std::cout << req2.pwd() << std::endl;
    }

    return 0;
}

int main()
{
    // LoginReponse rsp;

    // ResultCode *rc = rsp.mutable_result();
    // rc->set_errcode(1);
    // rc->set_errmsg("登录处理失败了");

    GetFriendListsResponse rsp;
    ResultCode *rc = rsp.mutable_result();
    rc->set_errcode(0);
    User *user1 = rsp.add_friend_list();
    user1->set_name("zhangsan");
    user1->set_age(23);
    user1->set_sex(User::MAN);

    User *user2 = rsp.add_friend_list();
    user2->set_name("lisi");
    user2->set_age(24);
    user2->set_sex(User::WOMAN);

    std::cout << rsp.friend_list_size() << std::endl;
    return 0;
}