// astar_parallel.cpp

#include "astar_parallel.h"
#include <future>

std::vector<PathResult> astar_parallel(
    const Grid& grid,
    const std::vector<PathJob>& jobs,
    size_t numThreads)
{
    ThreadPool pool(numThreads);

    // Submit every job to the thread pool
    std::vector<std::future<PathResult>> futures;
    futures.reserve(jobs.size());

    for (const PathJob& job : jobs) {
        futures.emplace_back(
            pool.submit([&grid, job]() {
                return astar_single(grid, job.start, job.goal);
            })
        );
    }

    // Collect all results
    std::vector<PathResult> results;
    results.reserve(jobs.size());

    for (auto& f : futures) {
        results.push_back(f.get());
    }

    return results;
}