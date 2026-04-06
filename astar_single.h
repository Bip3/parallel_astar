// astar_single.h
// Classic single-threaded A* pathfinding on a 2D grid.

#pragma once

#include "grid.h"
#include <vector>
#include <optional>

// The result of a single A* search
struct PathResult {
    std::vector<Cell> path;   // sequence of cells from start to goal, empty if no path found
    int nodesExplored = 0;    // how many nodes were popped from the open set
    bool found = false;
};

// Runs A* from start to goal on the given grid.
// Returns a PathResult containing the path and stats.
PathResult astar_single(const Grid& grid, Cell start, Cell goal);