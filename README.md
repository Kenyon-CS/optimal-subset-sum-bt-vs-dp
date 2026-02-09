# Optimal Subset Sum (Minimum-Cardinality) — Backtracking vs Dynamic Programming (C++17)

This repo benchmarks two **exact** algorithms for the **optimal subset sum** variant:

> Given a set of positive integers `A` and a target sum `T`, find a subset whose elements sum to `T`
> using the **fewest number of elements** (minimum cardinality). If no subset exists, report "no solution".

Included solvers:

- **Backtracking (branch & bound)**: exponential in worst case, with pruning + optional timeout.
- **Dynamic Programming (min-cardinality subset sum)**: `O(n * T)` time and `O(T)` memory (with reconstruction).

## Build

```bash
make
```

Binary is written to `./bin/subset_bench`.

## Run benchmark

```bash
./bin/subset_bench --size 28 --tests 200 --maxval 100 --seed 1
```

Options:

- `--size <k>`: number of set elements
- `--tests <N>`: number of random target queries
- `--maxval <m>`: each set element is uniform in `[1, m]`
- `--seed <s>`: RNG seed
- `--timeout-ms <ms>`: (default 50) per-target timeout for backtracking; set to 0 for no timeout
- `--target-max <x>`: cap random targets to `[1, min(sum(A), x)]` (optional)

## Notes on fairness

- Both solvers attempt to return an **optimal** solution (fewest elements).
- Backtracking can become extremely slow for larger `--size` and/or larger target ranges.
  Use `--timeout-ms` to keep the benchmark responsive.

## Files

- `src/dp_solver.*` — DP solver + reconstruction
- `src/bt_solver.*` — backtracking with pruning + optional timeout
- `src/main.cpp` — benchmark driver
