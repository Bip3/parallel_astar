// grid.cpp

#include "grid.h"
#include <iostream>

Grid::Grid(int width, int height, float obstacleDensity, unsigned int seed)
    : m_width(width), m_height(height), m_cells(width* height, true)
{
    assert(obstacleDensity >= 0.0f && obstacleDensity < 1.0f);

    std::mt19937 rng(seed);
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);

    for (int y = 0; y < m_height; ++y) {
        for (int x = 0; x < m_width; ++x) {
            if (dist(rng) < obstacleDensity) {
                m_cells[index(x, y)] = false; // mark as obstacle
            }
        }
    }
}

bool Grid::inBounds(int x, int y) const {
    return x >= 0 && x < m_width && y >= 0 && y < m_height;
}

bool Grid::isPassable(int x, int y) const {
    if (!inBounds(x, y)) return false;
    return m_cells[index(x, y)];
}

std::vector<Cell> Grid::neighbours(const Cell& c) const {
    // 4-directional movement: up, down, left, right
    static const int dx[] = { 0,  0, -1, 1 };
    static const int dy[] = { -1, 1,  0, 0 };

    std::vector<Cell> result;
    result.reserve(4);

    for (int i = 0; i < 4; ++i) {
        int nx = c.x + dx[i];
        int ny = c.y + dy[i];
        if (isPassable(nx, ny)) {
            result.push_back({ nx, ny });
        }
    }

    return result;
}

void Grid::print(const std::vector<Cell>& path) const {
    // Build a set of path cells for O(1) lookup
    std::vector<bool> onPath(m_width * m_height, false);
    for (const auto& c : path) {
        if (inBounds(c)) onPath[index(c.x, c.y)] = true;
    }

    for (int y = 0; y < m_height; ++y) {
        for (int x = 0; x < m_width; ++x) {
            if (onPath[index(x, y)])       std::cout << '*';
            else if (!isPassable(x, y))    std::cout << '#';
            else                           std::cout << '.';
        }
        std::cout << '\n';
    }
}