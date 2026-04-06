# Parallel A* Pathfinder

A C++ implementation of the A* pathfinding algorithm, first written as a clean single-threaded baseline, then parallelized using a custom thread pool built on the C++ standard library. Written as a coding sample for disbelief.

---

## What This Project Does

This program finds the shortest path between two points on a 2D grid, navigating around randomly generated obstacles. It then runs 500 of those searches back to back — first on a single thread, then distributing the work across 2, 4, 8, and 16 threads — and reports how much faster the parallel version runs.

The grid is read-only and shared across all threads with zero lock contention on the search itself, meaning threads never block each other while doing actual pathfinding work.

---

## How the Algorithm Works

A* is a best-first search algorithm that finds the shortest path between two points. It works by maintaining an **open set** of candidate nodes, always expanding whichever node looks most promising based on a score:

```
f(n) = g(n) + h(n)
```

- `g(n)` — the known cost to reach this node from the start
- `h(n)` — a heuristic estimate of the cost to reach the goal from here

This project uses **Manhattan distance** as the heuristic, which is optimal for 4-directional grid movement. A* is guaranteed to find the shortest path as long as the heuristic never overestimates the true cost.

### Why Parallelizing A* Is Non-Trivial

A single A* search is inherently sequential — each step depends on the result of the previous one. The most practical way to parallelize it is to run many independent searches concurrently, which is exactly what this project does. Each start/goal pair is dispatched as a task to a thread pool, workers pick up jobs as they finish, and results are collected via `std::future`.

### Thread Pool Design

The thread pool is built from scratch using:

- `std::thread` — one persistent worker thread per slot
- `std::mutex` + `std::condition_variable` — workers sleep when idle and wake when a task arrives
- `std::packaged_task` + `std::future` — lets the caller retrieve results asynchronously

This avoids the overhead of spawning and destroying threads for every job, which would dominate runtime for short tasks.

---

## Benchmark Results

Run on a 512×512 grid with 30% obstacle density, solving 500 independent start→goal pairs.

| Version         | Time (ms) | Paths Found | Speedup |
|-----------------|-----------|-------------|---------|
| Single-threaded | 18432.52  | 487 / 500   | 1.00x   |
| 2 threads       | 9557.60   | 487 / 500   | 1.93x   |
| 4 threads       | 5589.25   | 487 / 500   | 3.30x   |
| 8 threads       | 4686.24   | 487 / 500   | 3.93x   |
| 16 threads      | 4167.95   | 487 / 500   | 4.42x   |

The 13 paths not found are expected — some start/goal pairs end up in isolated regions of the grid that are completely surrounded by obstacles.

---

## Why Speedup Tapers Off

The results follow a well-known pattern called **Amdahl's Law**: the maximum speedup from parallelism is limited by the portion of the program that must still run sequentially.

In this case, the sequential bottleneck is the thread pool's task queue — threads must briefly lock a mutex to pull the next job. As thread count grows, this coordination overhead becomes a larger fraction of total time, and adding more threads returns less and less benefit.

There's also a hardware ceiling: the test machine has 4 physical cores. Beyond that, the OS is context-switching threads rather than running them truly in parallel, which is why the jump from 8 to 16 threads is smaller than from 4 to 8.

---
