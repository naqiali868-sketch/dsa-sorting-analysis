# Sorting Algorithms — Comparative Performance Analysis

A small C++ benchmark I built for my Data Structures & Algorithms course
(BS Software Engineering, FUUAST Islamabad) to compare sorting algorithms
with real measurements instead of only Big-O theory.

## What it does

`sorting_benchmark.cpp` times five approaches — Bubble Sort, Insertion Sort,
Merge Sort, Quick Sort (last-element pivot), and `std::sort` as a baseline —
on three input patterns (random, already sorted, reversed) at
n = 1,000 / 5,000 / 10,000 / 50,000. Every run verifies the output is
actually sorted before reporting a time.

`pivot_fix.cpp` tests one fix for Quick Sort's worst case: choosing the
pivot as the median of the first, middle, and last elements
(median-of-three) instead of always taking the last element.

## How to run

```bash
g++ -O2 -std=c++17 sorting_benchmark.cpp -o sorting_benchmark
./sorting_benchmark

g++ -O2 -std=c++17 pivot_fix.cpp -o pivot_fix
./pivot_fix
```

Both print CSV, so results are easy to graph or compare across machines.

## What I found (n = 10,000, mean of 3 runs)

- **Quick Sort collapses on sorted input.** 0.98 ms on random data, but
  49.51 ms on already-sorted data — about 50x slower, because a
  last-element pivot degrades it toward O(n^2).
- **The median-of-three pivot fixes it.** Sorted input drops from
  ~46 ms to ~0.16 ms, with random-input performance basically unchanged.
- **Bubble Sort has opposite extremes.** Fastest of all on sorted input
  (0.008 ms, early exit) and slowest on reversed input (606.81 ms).
- **Merge Sort barely cares about input pattern** (~0.50 ms sorted and
  reversed) — that consistency is what its extra O(n) memory buys.
- Random-input ranking at n = 10,000: `std::sort` 0.89 ms, Quick 0.98 ms,
  Merge 1.57 ms, Insertion 14.92 ms, Bubble 309.31 ms.

Full numbers are in `results/`, graphs in `graphs/`. Timings vary by
machine — the patterns are the point, not the exact milliseconds.
Bubble and Insertion stop at n = 10,000 by design; at n = 50,000 their
O(n^2) cost adds waiting, not insight.

## Complexity reference

| Algorithm | Best | Average | Worst | Extra space |
|---|---|---|---|---|
| Bubble (early exit) | O(n) | O(n^2) | O(n^2) | O(1) |
| Insertion | O(n) | O(n^2) | O(n^2) | O(1) |
| Merge | O(n log n) | O(n log n) | O(n log n) | O(n) |
| Quick | O(n log n) | O(n log n) | O(n^2) | O(log n) |

## What I learned

Big-O describes growth, but the input pattern decides which case you
actually live in. A "fast" algorithm with a bad pivot choice can lose to
its own worst case on the most ordinary data there is — data that is
already sorted.
