// thread_pool.h
// A simple reusable thread pool.
// Workers sleep until a task is available, then wake and execute it.

#pragma once

#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <future>

class ThreadPool {
public:
    explicit ThreadPool(size_t numThreads);
    ~ThreadPool();

    // Submit a task and get a future to retrieve the result later
    template<typename F, typename... Args>
    auto submit(F&& f, Args&&... args) -> std::future<decltype(f(args...))>;

    size_t threadCount() const { return m_workers.size(); }

private:
    std::vector<std::thread>          m_workers;
    std::queue<std::function<void()>> m_tasks;
    std::mutex                        m_mutex;
    std::condition_variable           m_condition;
    bool                              m_stop = false;
};

// --- Template implementation (must live in header) ---

template<typename F, typename... Args>
auto ThreadPool::submit(F&& f, Args&&... args) -> std::future<decltype(f(args...))>
{
    using ReturnType = decltype(f(args...));

    // Package the task so we can get a future from it
    auto task = std::make_shared<std::packaged_task<ReturnType()>>(
        std::bind(std::forward<F>(f), std::forward<Args>(args)...)
    );

    std::future<ReturnType> result = task->get_future();

    {
        std::unique_lock<std::mutex> lock(m_mutex);
        if (m_stop) throw std::runtime_error("ThreadPool is stopped");
        m_tasks.emplace([task]() { (*task)(); });
    }

    m_condition.notify_one(); // wake one sleeping worker
    return result;
}