#pragma once
#include "mprpcconfig.h"

// mprpc的初始化类
class MprpcApplication
{
public:
    // provder -i config.conf
    static void Init(int argc, char **argv);
    static MprpcApplication &GetInstance();
    static MprpcConfig &GetConfig();

private:
    static MprpcConfig m_config;

    MprpcApplication() {}
    MprpcApplication(const MprpcApplication &) = delete;
    MprpcApplication(MprpcApplication &&) = delete;
};