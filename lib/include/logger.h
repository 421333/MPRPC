#pragma once
#include "lockqueue.h"
#include <string>
enum LogLevel
{
    INFO,
    ERROR
};

// mprpc提供的日志系统
class Logger
{
public:
    // 获取日志的单例
    static Logger &GetInstance();
    // 设置日志的级别
    void SetLogLevel(LogLevel level);
    // 写日志
    void Log(std::string msg);

private:
    int m_logLevel;                   // 记录日志级别
    LockQueue<std::string> m_lockQue; // 日志的缓冲队列

    Logger();
    Logger(const Logger &) = delete;
    Logger(Logger &&) = delete;
};

// 定义可变参数宏
#define LOG_INFO(logmsgformat, ...)                        \
    do                                                     \
    {                                                      \
        Logger &logger = Logger::GetInstance();            \
        logger.SetLogLevel(INFO);                          \
        char buff[1024] = {0};                             \
        snprintf(buff, 1024, logmsgformat, ##__VA_ARGS__); \
        logger.Log(buff);                                  \
    } while (0)

#define LOG_ERROR(logmsgformat, ...)                       \
    do                                                     \
    {                                                      \
        Logger &logger = Logger::GetInstance();            \
        logger.SetLogLevel(ERROR);                         \
        char buff[1024] = {0};                             \
        snprintf(buff, 1024, logmsgformat, ##__VA_ARGS__); \
        logger.Log(buff);                                  \
    } while (0)