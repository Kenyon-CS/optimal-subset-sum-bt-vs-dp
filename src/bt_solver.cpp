#include "bt_solver.hpp"
#include <algorithm>
#include <chrono>

using bench_clock = std::chrono::steady_clock;

namespace {

struct Item { int val; };

void dfs(const std::vector<Item>& items,
         const std::vector<int>& suffix_sum,
         int idx,
         int target_remaining,
         std::vector<int>& current,
         std::vector<int>& best,
         int& best_k,
         const bench_clock::time_point& t0,
         std::int64_t timeout_ms,
         bool& timed_out) {

    if (timed_out) return;

    if (timeout_ms > 0) {
        auto now = bench_clock::now();
        auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(now - t0).count();
        if (elapsed_ms > timeout_ms) { timed_out = true; return; }
    }

    if (target_remaining == 0) {
        int k = (int)current.size();
        if (k < best_k) { best_k = k; best = current; }
        return;
    }

    if (idx >= (int)items.size()) return;

    if ((int)current.size() >= best_k) return;
    if (suffix_sum[idx] < target_remaining) return;

    int v = items[idx].val;

    if (v <= target_remaining) {
        current.push_back(v);
        dfs(items, suffix_sum, idx + 1, target_remaining - v, current, best, best_k, t0, timeout_ms, timed_out);
        current.pop_back();
    }

    dfs(items, suffix_sum, idx + 1, target_remaining, current, best, best_k, t0, timeout_ms, timed_out);
}

} // namespace

Solution BacktrackingSolver::solve(const std::vector<int>& a, int target, std::int64_t timeout_ms) const {
    Solution sol;
    sol.target = target;
    if (target < 0) return sol;
    if (target == 0) { sol.found = true; sol.card = 0; return sol; }

    std::vector<Item> items;
    items.reserve(a.size());
    for (int x : a) if (x > 0) items.push_back({x});

    std::sort(items.begin(), items.end(), [](const Item& p, const Item& q){ return p.val > q.val; });

    std::vector<int> suffix_sum(items.size() + 1, 0);
    for (int i = (int)items.size() - 1; i >= 0; i--) suffix_sum[i] = suffix_sum[i + 1] + items[i].val;

    std::vector<int> current, best;
    int best_k = (int)items.size() + 1;

    bool timed_out = false;
    auto t0 = bench_clock::now();

    dfs(items, suffix_sum, 0, target, current, best, best_k, t0, timeout_ms, timed_out);

    sol.timed_out = timed_out;

    if (best_k <= (int)items.size()) {
        sol.found = true;
        sol.card = best_k;
        sol.subset = best;
    } else {
        sol.found = false;
    }

    return sol;
}
