// Comparative Performance Analysis of Sorting Algorithms
// Starter implementation for learning and experimentation.
// Algorithms: Bubble, Insertion, Merge, Quick, and std::sort (baseline)
// Compile: g++ -O2 -std=c++17 sorting_benchmark.cpp -o sorting_benchmark
// Run:     ./sorting_benchmark            (prints a table)
//          ./sorting_benchmark > results.csv   (save for graphs)

#include <algorithm>
#include <chrono>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using namespace std;
using Clock = chrono::steady_clock;

void bubbleSort(vector<int>& a) {
    int n = (int)a.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (a[j] > a[j + 1]) { swap(a[j], a[j + 1]); swapped = true; }
        }
        if (!swapped) break; // already sorted: best case O(n)
    }
}

void insertionSort(vector<int>& a) {
    int n = (int)a.size();
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; j--; }
        a[j + 1] = key;
    }
}

void mergeStep(vector<int>& a, int l, int m, int r) {
    vector<int> left(a.begin() + l, a.begin() + m + 1);
    vector<int> right(a.begin() + m + 1, a.begin() + r + 1);
    size_t i = 0, j = 0; int k = l;
    while (i < left.size() && j < right.size())
        a[k++] = (left[i] <= right[j]) ? left[i++] : right[j++];
    while (i < left.size())  a[k++] = left[i++];
    while (j < right.size()) a[k++] = right[j++];
}

void mergeSort(vector<int>& a, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(a, l, m);
    mergeSort(a, m + 1, r);
    mergeStep(a, l, m, r);
}

int partitionStep(vector<int>& a, int l, int r) {
    int pivot = a[r], i = l - 1; // Lomuto partition, last element as pivot
    for (int j = l; j < r; j++)
        if (a[j] < pivot) swap(a[++i], a[j]);
    swap(a[i + 1], a[r]);
    return i + 1;
}

void quickSort(vector<int>& a, int l, int r) {
    if (l >= r) return;
    int p = partitionStep(a, l, r);
    quickSort(a, l, p - 1);
    quickSort(a, p + 1, r);
}

vector<int> makeData(int n, const string& kind, mt19937& rng) {
    vector<int> a(n);
    iota(a.begin(), a.end(), 1);
    if (kind == "random") shuffle(a.begin(), a.end(), rng);
    else if (kind == "reversed") reverse(a.begin(), a.end());
    // "sorted" stays as-is
    return a;
}

template <typename F>
double timeMs(F&& fn, vector<int> data, bool& ok) {
    auto t0 = Clock::now();
    fn(data);
    auto t1 = Clock::now();
    ok = is_sorted(data.begin(), data.end());
    return chrono::duration<double, milli>(t1 - t0).count();
}

int main() {
    mt19937 rng(42); // fixed seed: every run uses the same data
    vector<int> sizes = {1000, 5000, 10000, 50000};
    vector<string> kinds = {"random", "sorted", "reversed"};

    cout << "algorithm,input_type,n,time_ms,correct\n";
    for (int n : sizes) {
        for (const string& kind : kinds) {
            vector<int> base = makeData(n, kind, rng);
            bool ok = false; double t = 0;

            // Skip the O(n^2) sorts at the largest size to keep the demo fast.
            if (n <= 10000) {
                t = timeMs([](vector<int>& a){ bubbleSort(a); }, base, ok);
                cout << "Bubble," << kind << "," << n << "," << t << "," << ok << "\n";
                t = timeMs([](vector<int>& a){ insertionSort(a); }, base, ok);
                cout << "Insertion," << kind << "," << n << "," << t << "," << ok << "\n";
            }
            t = timeMs([](vector<int>& a){ mergeSort(a, 0, (int)a.size() - 1); }, base, ok);
            cout << "Merge," << kind << "," << n << "," << t << "," << ok << "\n";
            // Quick Sort with last-element pivot is O(n^2) on sorted/reversed
            // input and can overflow the stack at large n, so cap it there.
            if (!(n == 50000 && kind != "random")) {
                t = timeMs([](vector<int>& a){ quickSort(a, 0, (int)a.size() - 1); }, base, ok);
                cout << "Quick," << kind << "," << n << "," << t << "," << ok << "\n";
            }
            t = timeMs([](vector<int>& a){ sort(a.begin(), a.end()); }, base, ok);
            cout << "std::sort," << kind << "," << n << "," << t << "," << ok << "\n";
        }
    }
    return 0;
}
