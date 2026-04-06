// astar_parallel.h
// Parallel A* - dispatches multiple independent pathfinding jobs
// across a thread pool and collects results.

#pragma once

#include "grid.h"
#include "astar_single.h"
#include "thread_pool.h"
#include <vector>

// One job = one start/goal pair to solve
struct PathJob {
    Cell start;
    Cell goal;
};

// Runs N pathfinding jobs in parallel using the given number of threads.
// The grid is read-only and shared safely across all threads.
std::vector<PathResult> astar_parallel(
    const Grid& grid,
    const std::vector<PathJob>& jobs,
    size_t numThreads
);