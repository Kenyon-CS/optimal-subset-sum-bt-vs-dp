#pragma once
#include "util.hpp"
#include <vector>
#include <cstdint>

class BacktrackingSolver {
public:
    // timeout_ms: per-target time limit; 0 means no timeout.
    Solution solve(const std::vector<int>& a, int target, std::int64_t timeout_ms) const;
};
