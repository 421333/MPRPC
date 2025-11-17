#include "logger.h"
#include <time.h>
#include <iostream>
#include <thread>
Logger::Logger()
{
    // 启动专门的写日志线程
    std::thread writeLogTask([this]() { //
        while (true)
        {
            // 获取当天的日期，然后取日志信息，写入相应的日志文件中 a+
            time_t now = time(nullptr);  // 获取当前时间的时间戳
            tm *nowtm = localtime(&now); // 年月日时分秒
            char file_name[128];
            snprintf(file_name, sizeof(file_name), "%d_%d_%d_log.txt", nowtm->tm_year + 1900, nowtm->tm_mon + 1, nowtm->tm_mday);

            FILE *pf = fopen(file_name, "a+");
            if (nullptr == pf)
            {
                std::cout << "logger file:" << file_name << "open failed!" << std::endl;
                exit(EXIT_FAILURE);
            }

            // 从队列中取数据
            std::string msg = m_lockQue.Pop();

            // 添加时间
            char time_buff[128] = {0};
            snprintf(time_buff, 128, "%d:%d:%d => [%s]", nowtm->tm_hour, nowtm->tm_min, nowtm->tm_sec, m_logLevel == INFO ? "INFO" : "ERROR");
            msg.insert(0, time_buff);

            msg.append("\n");
            fputs(msg.c_str(), pf);
            // 优化点：可以在队列不为空的时候再关闭文件，避免频繁关闭打开文件
            fclose(pf);
        }
    });

    // 设置分离线程
    writeLogTask.detach();
}

// 单例模式
Logger &Logger::GetInstance()
{
    static Logger instance;
    return instance;
}
// 设置日志的级别
void Logger::SetLogLevel(LogLevel level)
{
    m_logLevel = level;
}

// 写日志  把日志信息写入到lockqueue中
void Logger::Log(std::string msg)
{
    m_lockQue.Push(msg);
}