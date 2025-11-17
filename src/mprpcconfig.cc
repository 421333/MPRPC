#include "mprpcconfig.h"
#include <iostream>
#include <string>
#include <unistd.h>

// 负责解析加载 配置文件
void MprpcConfig::LoadConfigFile(const char *config_file)
{
    char curPath[512] = {0};
    if (nullptr == getcwd(curPath, 512))
    {
        std::cout << "getcwd() failed!" << std::endl;
        return;
    }

    // 使用单独的缓冲区存储完整路径
    char fullPath[1024] = {0};
    int ret = snprintf(fullPath, sizeof(fullPath), "%s/%s", curPath, config_file);
    // 检查是否截断
    if (ret >= sizeof(fullPath))
    {
        std::cout << "Path too long!" << std::endl;
        return;
    }

    FILE *pf = fopen(fullPath, "r");
    if (nullptr == pf)
    {
        std::cout << config_file << "is not exist!" << std::endl;
        return;
    }

    // 1.注释，正确的配置项，3.去掉开头多余的空格
    while (!feof(pf))
    {
        char buf[512] = {0};
        fgets(buf, 512, pf);
        // 去掉字符串前面的多余空格
        std::string read_buf(buf);
        // 去除字符串前后的多余空格
        Trim(read_buf);
        // 判断#注释
        if (read_buf[0] == '#' || read_buf.empty())
        {
            continue;
        }
        // 判断配置项
        int idx = read_buf.find('=');
        if (idx == -1)
        {
            // 配置项不合法
            continue;
        }
        std::string key;
        std::string value;
        key = read_buf.substr(0, idx);
        // 去除key前后的空格
        Trim(key);
        // value = 127.0.0.1\n
        int endidx = read_buf.find('\n', idx);
        value = read_buf.substr(idx + 1, endidx - idx - 1);
        // 去除value前后的空格
        Trim(value);
        m_configMap.insert({key, value});
    }
}
// 查询配置项信息
std::string MprpcConfig::Load(std::string key)
{
    auto it = m_configMap.find(key);
    if (it == m_configMap.end())
    {
        return "";
    }
    return it->second;
}

void MprpcConfig::Trim(std::string &src_buf)
{
    int idx = src_buf.find_first_not_of(' ');
    if (idx != -1)
    {
        // 说明字符串前面有空格
        src_buf = src_buf.substr(idx, src_buf.size() - idx);
    }

    // 去掉字符串后面多余的空格
    idx = src_buf.find_last_not_of(' ');
    if (idx != -1)
    {
        src_buf = src_buf.substr(0, idx + 1);
    }
}