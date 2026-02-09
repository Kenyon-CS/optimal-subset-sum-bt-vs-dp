#include "dp_solver.hpp"
#include <algorithm>
#include <limits>

Solution DPSolver::solve(const std::vector<int>& a, int target) const {
    Solution sol;
    sol.target = target;

    if (target < 0) return sol;
    if (target == 0) { sol.found = true; sol.card = 0; return sol; }

    const int INF = std::numeric_limits<int>::max() / 4;
    std::vector<int> dp(target + 1, INF);
    std::vector<int> prev_sum(target + 1, -1);
    std::vector<int> used_idx(target + 1, -1);

    dp[0] = 0;

    for (int i = 0; i < (int)a.size(); i++) {
        int val = a[i];
        if (val <= 0) continue;
        for (int s = target; s >= val; s--) {
            if (dp[s - val] + 1 < dp[s]) {
                dp[s] = dp[s - val] + 1;
                prev_sum[s] = s - val;
                used_idx[s] = i;
            }
        }
    }

    if (dp[target] >= INF) {
        sol.found = false;
        return sol;
    }

    sol.found = true;
    sol.card = dp[target];

    // Reconstruct one optimal subset.
    int s = target;
    while (s > 0) {
        int i = used_idx[s];
        if (i < 0) break;
        sol.subset.push_back(a[i]);
        s = prev_sum[s];
        if (s < 0) break;
    }

    std::sort(sol.subset.begin(), sol.subset.end(), std::greater<int>());
    return sol;
}
