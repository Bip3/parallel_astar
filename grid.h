// grid.h
// 2D grid representation for A* pathfinding.

#pragma once

#include <vector>
#include <random>
#include <cassert>

struct Cell {
    int x, y;

    bool operator==(const Cell& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Cell& other) const {
        return !(*this == other);
    }
};

struct CellHash {
    size_t operator()(const Cell& c) const {
        return std::hash<int>()(c.x) ^ (std::hash<int>()(c.y) << 16);
    }
};

class Grid {
public:
    Grid(int width, int height, float obstacleDensity, unsigned int seed = 42);

    bool isPassable(int x, int y) const;
    bool isPassable(const Cell& c) const { return isPassable(c.x, c.y); }

    bool inBounds(int x, int y) const;
    bool inBounds(const Cell& c) const { return inBounds(c.x, c.y); }

    std::vector<Cell> neighbours(const Cell& c) const;

    int width()  const { return m_width; }
    int height() const { return m_height; }

    void print(const std::vector<Cell>& path = {}) const;

private:
    int m_width, m_height;
    std::vector<bool> m_cells;

    int index(int x, int y) const { return y * m_width + x; }
};