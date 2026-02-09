#pragma once
#include "util.hpp"
#include <vector>

class DPSolver {
public:
    // Exact min-cardinality subset sum for positive integers.
    Solution solve(const std::vector<int>& a, int target) const;
};
