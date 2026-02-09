#include "dp_solver.hpp"
#include "bt_solver.hpp"
#include "util.hpp"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using bench_clock = std::chrono::steady_clock;

static void usage(const char* prog) {
    std::cerr
      << "Usage: " << prog << " [--size k] [--tests N] [--maxval m] [--seed s] [--timeout-ms ms] [--target-max x]\n"
      << "  --size k        number of elements in the set (default 26)\n"
      << "  --tests N       number of random targets to test (default 200)\n"
      << "  --maxval m      each set value is uniform in [1,m] (default 100)\n"
      << "  --seed s        RNG seed (default 1)\n"
      << "  --timeout-ms ms per-target timeout for backtracking; 0=none (default 50)\n"
      << "  --target-max x  cap targets to <= x (default: no cap)\n";
}

static bool parse_int_arg(int& i, int argc, char** argv, const std::string& name, int& out) {
    if (std::string(argv[i]) == name) {
        if (i + 1 >= argc) return false;
        out = std::atoi(argv[i + 1]);
        i += 1;
        return true;
    }
    return false;
}

int main(int argc, char** argv) {
    int size = 26;
    int tests = 200;
    int maxval = 100;
    int seed = 1;
    int timeout_ms = 50;
    int target_max = -1;

    for (int i = 1; i < argc; i++) {
        int tmp;
        if (parse_int_arg(i, argc, argv, "--size", tmp)) { size = tmp; continue; }
        if (parse_int_arg(i, argc, argv, "--tests", tmp)) { tests = tmp; continue; }
        if (parse_int_arg(i, argc, argv, "--maxval", tmp)) { maxval = tmp; continue; }
        if (parse_int_arg(i, argc, argv, "--seed", tmp)) { seed = tmp; continue; }
        if (parse_int_arg(i, argc, argv, "--timeout-ms", tmp)) { timeout_ms = tmp; continue; }
        if (parse_int_arg(i, argc, argv, "--target-max", tmp)) { target_max = tmp; continue; }

        if (std::string(argv[i]) == "--help" || std::string(argv[i]) == "-h") {
            usage(argv[0]);
            return 0;
        }

        std::cerr << "Unknown arg: " << argv[i] << "\n";
        usage(argv[0]);
        return 1;
    }

    if (size <= 0 || tests <= 0 || maxval <= 0) {
        std::cerr << "Invalid parameters.\n";
        return 1;
    }

    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist_val(1, maxval);

    std::vector<int> a;
    a.reserve(size);
    for (int i = 0; i < size; i++) a.push_back(dist_val(rng));

    int sumA = 0;
    for (int x : a) sumA += x;

    int target_hi = sumA;
    if (target_max > 0) target_hi = std::min(target_hi, target_max);
    if (target_hi <= 0) target_hi = 1;

    std::uniform_int_distribution<int> dist_target(1, target_hi);

    DPSolver dp;
    BacktrackingSolver bt;

    BenchResult br;
    br.tests = tests;

    for (int t = 0; t < tests; t++) {
        int target = dist_target(rng);

        auto d0 = bench_clock::now();
        
        Solution sdp = dp.solve(a, target);
        auto d1 = bench_clock::now();

        br.dp_ns += std::chrono::duration_cast<std::chrono::nanoseconds>(d1 - d0).count();
        if (sdp.found) br.dp_found++; else br.dp_nosol++;

        auto b0 = bench_clock::now();
        Solution sbt = bt.solve(a, target, timeout_ms);
        auto b1 = bench_clock::now();
        br.bt_ns += std::chrono::duration_cast<std::chrono::nanoseconds>(b1 - b0).count();
        if (sbt.timed_out) br.bt_timeouts++;
        if (sbt.found) br.bt_found++; else br.bt_nosol++;

        if (!sbt.timed_out && sdp.found && sbt.found && sdp.card != sbt.card) br.mismatches++;
    }

    auto ns_to_ms = [](std::int64_t ns) -> double { return (double)ns / 1e6; };

    std::cout << "Set size: " << size << ", maxval: " << maxval << ", seed: " << seed << "\n";
    std::cout << "Set sum: " << sumA << ", target range: [1," << target_hi << "]\n";
    std::cout << "Set A: [" << join_ints(a) << "]\n\n";

    double dp_ms = ns_to_ms(br.dp_ns);
    double bt_ms = ns_to_ms(br.bt_ns);

    std::cout << "Tests: " << br.tests << "\n";
    std::cout << "DP:  found=" << br.dp_found << " nosol=" << br.dp_nosol
              << " total=" << dp_ms << " ms\n";
    std::cout << "BT:  found=" << br.bt_found << " nosol=" << br.bt_nosol
              << " timeouts=" << br.bt_timeouts << " (timeout-ms=" << timeout_ms << ")"
              << " total=" << bt_ms << " ms\n";

    if (br.mismatches > 0) {
        std::cout << "WARNING: mismatches (DP card != BT card) on " << br.mismatches
                  << " tests where BT did not timeout.\n";
    } else {
        std::cout << "Sanity: no DP/BT cardinality mismatches (excluding BT timeouts).\n";
    }

    if (dp_ms > 0.0) std::cout << "\nSpeed ratio (BT/DP): " << (bt_ms / dp_ms) << "x\n";
    if (bt_ms > 0.0) std::cout << "Speed ratio (DP/BT): " << (dp_ms / bt_ms) << "x\n";

    return 0;
}
