// astar_single.cpp
// Implementation of single-threaded A*.

#include "astar_single.h"

#include <unordered_map>
#include <queue>
#include <cmath>
#include <algorithm>

// Heuristic: Manhattan distance (good for 4-directional grids)
static int heuristic(const Cell& a, const Cell& b) {
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

// Entry in the open set priority queue
struct OpenNode {
    int fScore;
    Cell cell;

    // Min-heap: lowest fScore has highest priority
    bool operator>(const OpenNode& other) const {
        return fScore > other.fScore;
    }
};

// Reconstructs the path by walking back through the cameFrom map
static std::vector<Cell> reconstructPath(
    const std::unordered_map<Cell, Cell, CellHash>& cameFrom,
    Cell current)
{
    std::vector<Cell> path;
    while (cameFrom.count(current)) {
        path.push_back(current);
        current = cameFrom.at(current);
    }
    path.push_back(current); // push the start node
    std::reverse(path.begin(), path.end());
    return path;
}

PathResult astar_single(const Grid& grid, Cell start, Cell goal) {
    PathResult result;

    // Edge cases
    if (!grid.isPassable(start) || !grid.isPassable(goal)) {
        return result;
    }

    if (start == goal) {
        result.path = { start };
        result.found = true;
        return result;
    }

    // gScore[c] = cheapest known cost from start to c
    std::unordered_map<Cell, int, CellHash> gScore;
    gScore[start] = 0;

    // cameFrom[c] = which cell we came from to reach c
    std::unordered_map<Cell, Cell, CellHash> cameFrom;

    // Open set: cells to be evaluated, ordered by fScore
    std::priority_queue<OpenNode, std::vector<OpenNode>, std::greater<OpenNode>> openSet;
    openSet.push({ heuristic(start, goal), start });

    while (!openSet.empty()) {
        Cell current = openSet.top().cell;
        openSet.pop();
        result.nodesExplored++;

        if (current == goal) {
            result.path = reconstructPath(cameFrom, current);
            result.found = true;
            return result;
        }

        int currentG = gScore.count(current) ? gScore[current] : INT_MAX;

        for (const Cell& neighbour : grid.neighbours(current)) {
            int tentativeG = currentG + 1; // all edges cost 1

            int neighbourG = gScore.count(neighbour) ? gScore[neighbour] : INT_MAX;

            if (tentativeG < neighbourG) {
                // This is a better path to neighbour
                cameFrom[neighbour] = current;
                gScore[neighbour] = tentativeG;
                int f = tentativeG + heuristic(neighbour, goal);
                openSet.push({ f, neighbour });
            }
        }
    }

    // No path found
    return result;
}