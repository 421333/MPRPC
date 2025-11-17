#pragma once
#include <queue>
#include <mutex>
#include <thread>             // pthread_mutex_t
#include <condition_variable> // pthread_condition_t

// 异步写日志的日志队列
template <typename T>
class LockQueue
{
public:
    // 多个线程写
    void Push(const T &data)
    {
        // 线程会锁定互斥量 m_mtx，确保对队列 m_queue 的操作是线程安全的
        std::lock_guard<std::mutex> lock(m_mtx);
        m_queue.push(data);
        m_condvariable.notify_one();
    }
    /*
        queue中push进入新元素，通知一个被阻塞的线程，退出作用域，释放锁；
        queue中pop元素的时候，获取锁
                                    -> 队列不为空，弹出队头元素，并返回；
                                    -> 队列为空，则阻塞，等待push进入新元素，被唤醒;

    */

    // 一个线程读
    T Pop()
    {
        std::unique_lock<std::mutex> lock(m_mtx);
        while (m_queue.empty())
        {
            // 日志队列为空，线程进入wait状态，直到条件变量被通知 (notify_one() 或 notify_all())
            // 在这里，m_condvariable.wait(lock) 会让线程进入等待状态，直到条件变量被通知 (notify_one() 或 notify_all())，并且条件满足。

            // 这里会不会存在，尝试Pop时，持有锁，但是queue为空，导致进入循环体，线程被条件变量阻塞，这个时候锁没有释放，Push无法持有锁，还能push吗？
            // 不会出现此问题：调用 wait() 时会立即释放 unique_lock 持有的互斥量。当收到 notify_one() 或 notify_all() 信号时，线程会重新获取锁，然后 wait() 返回
            m_condvariable.wait(lock);
        }

        T data = m_queue.front();
        m_queue.pop();
        return data;
    }

private:
    std::queue<T> m_queue;
    std::mutex m_mtx;
    std::condition_variable m_condvariable;
};