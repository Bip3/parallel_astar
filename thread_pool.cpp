// thread_pool.cpp

#include "thread_pool.h"

ThreadPool::ThreadPool(size_t numThreads) {
    for (size_t i = 0; i < numThreads; ++i) {
        m_workers.emplace_back([this] {
            while (true) {
                std::function<void()> task;
                {
                    std::unique_lock<std::mutex> lock(m_mutex);

                    // Sleep until there's a task or we're stopping
                    m_condition.wait(lock, [this] {
                        return m_stop || !m_tasks.empty();
                    });

                    if (m_stop && m_tasks.empty()) return;

                    task = std::move(m_tasks.front());
                    m_tasks.pop();
                }
                task(); // execute outside the lock
            }
        });
    }
}

ThreadPool::~ThreadPool() {
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_stop = true;
    }
    m_condition.notify_all(); // wake all workers so they can exit
    for (std::thread& worker : m_workers) {
        worker.join();
    }
}