// parallel_astar.cpp
// Benchmark harness - compares single vs parallel A* across thread counts.

#include "parallel_astar.h"
#include "astar_parallel.h"
#include "timer.h"

// Generates N random valid (passable) start/goal pairs on the grid
std::vector<PathJob> generateJobs(const Grid& grid, int count, unsigned int seed) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> xDist(0, grid.width() - 1);
    std::uniform_int_distribution<int> yDist(0, grid.height() - 1);

    std::vector<PathJob> jobs;
    jobs.reserve(count);

    while ((int)jobs.size() < count) {
        Cell start = { xDist(rng), yDist(rng) };
        Cell goal  = { xDist(rng), yDist(rng) };

        if (grid.isPassable(start) && grid.isPassable(goal) && start != goal) {
            jobs.push_back({ start, goal });
        }
    }

    return jobs;
}

void printResults(const std::string& label,
                  const std::vector<PathResult>& results,
                  double ms,
                  double baselineMs)
{
    int found = 0;
    int totalNodes = 0;
    for (const auto& r : results) {
        if (r.found) found++;
        totalNodes += r.nodesExplored;
    }

    double speedup = baselineMs / ms;

    std::cout << std::left  << std::setw(22) << label
              << std::right << std::setw(8)  << std::fixed << std::setprecision(2) << ms << " ms"
              << "  |  paths: " << found << "/" << results.size()
              << "  |  nodes: " << totalNodes
              << "  |  speedup: " << std::setprecision(2) << speedup << "x"
              << "\n";
}

int main() {
    std::cout << "=== Parallel A* Benchmark ===\n\n";

    // --- Sanity check: small visual grid ---
    std::cout << "[ Sanity Check - 20x20 grid ]\n";
    Grid smallGrid(20, 20, 0.25f, 42);
    PathResult r = astar_single(smallGrid, {0,0}, {19,19});
    if (r.found) {
        smallGrid.print(r.path);
        std::cout << "Path length: " << r.path.size()
                  << " | Nodes explored: " << r.nodesExplored << "\n";
    } else {
        std::cout << "No path found.\n";
    }

    // --- Benchmark setup ---
    const int   GRID_SIZE    = 512;
    const float OBSTACLE_PCT = 0.30f;
    const int   NUM_JOBS     = 500;

    std::cout << "\n[ Benchmark ]\n";
    std::cout << "Grid: " << GRID_SIZE << "x" << GRID_SIZE
              << " | Obstacles: " << (int)(OBSTACLE_PCT * 100) << "%"
              << " | Jobs: " << NUM_JOBS << "\n\n";

    Grid grid(GRID_SIZE, GRID_SIZE, OBSTACLE_PCT, 99);
    std::vector<PathJob> jobs = generateJobs(grid, NUM_JOBS, 7);

    std::cout << std::left << std::setw(22) << "Version"
              << std::right << std::setw(8) << "Time"
              << "  |  Result\n";
    std::cout << std::string(70, '-') << "\n";

    // --- Single threaded baseline ---
    Timer t;
    std::vector<PathResult> singleResults;
    singleResults.reserve(NUM_JOBS);
    for (const auto& job : jobs) {
        singleResults.push_back(astar_single(grid, job.start, job.goal));
    }
    double baselineMs = t.elapsedMs();
    printResults("Single-threaded", singleResults, baselineMs, baselineMs);

    // --- Parallel with increasing thread counts ---
    for (size_t threads : {2, 4, 8, 16}) {
        t.reset();
        auto results = astar_parallel(grid, jobs, threads);
        double ms = t.elapsedMs();
        std::string label = std::to_string(threads) + " threads";
        printResults(label, results, ms, baselineMs);
    }

    std::cout << "\nDone.\n";
    return 0;
}