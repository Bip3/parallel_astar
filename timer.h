// timer.h
// A simple high-resolution timer for benchmarking.
// Header-only — no timer.cpp needed.

#pragma once

#include <chrono>
#include <string>
#include <iostream>
#include <iomanip>

class Timer {
public:
    // Starts the timer on construction
    Timer() : m_start(std::chrono::high_resolution_clock::now()) {}

    // Resets the timer
    void reset() {
        m_start = std::chrono::high_resolution_clock::now();
    }

    // Returns elapsed time in milliseconds
    double elapsedMs() const {
        auto now = std::chrono::high_resolution_clock::now();
        return std::chrono::duration<double, std::milli>(now - m_start).count();
    }

    // Prints elapsed time with a label
    void report(const std::string& label) const {
        std::cout << std::left << std::setw(25) << label
            << std::fixed << std::setprecision(2)
            << elapsedMs() << " ms\n";
    }

private:
    std::chrono::time_point<std::chrono::high_resolution_clock> m_start;
};
