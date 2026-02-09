#pragma once
#include <cstdint>
#include <string>
#include <vector>

struct Solution {
    bool found = false;
    bool timed_out = false;          // only used by backtracking
    int target = 0;
    int card = 0;                    // number of elements in subset (if found)
    std::vector<int> subset;         // values (not indices)
};

struct BenchResult {
    std::int64_t dp_ns = 0;
    std::int64_t bt_ns = 0;
    int tests = 0;
    int dp_found = 0;
    int bt_found = 0;
    int dp_nosol = 0;
    int bt_nosol = 0;
    int bt_timeouts = 0;
    int mismatches = 0;              // when both found and bt not timed out but card differs
};

inline std::string join_ints(const std::vector<int>& v, const std::string& sep=", ") {
    std::string out;
    for (size_t i = 0; i < v.size(); i++) {
        out += std::to_string(v[i]);
        if (i + 1 < v.size()) out += sep;
    }
    return out;
}
