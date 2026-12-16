// Pivot fix experiment: last-element pivot vs median-of-three pivot.
// Compile: g++ -O2 -std=c++17 pivot_fix.cpp -o pivot_fix
#include <algorithm>
#include <chrono>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>
using namespace std;
using Clock = chrono::steady_clock;

int partitionLast(vector<int>& a, int l, int r) {
    int pivot = a[r], i = l - 1;
    for (int j = l; j < r; j++) if (a[j] < pivot) swap(a[++i], a[j]);
    swap(a[i + 1], a[r]);
    return i + 1;
}
void quickLast(vector<int>& a, int l, int r) {
    if (l >= r) return;
    int p = partitionLast(a, l, r);
    quickLast(a, l, p - 1); quickLast(a, p + 1, r);
}
// Median-of-three: order a[l] <= a[mid] <= a[r], then use a[mid] as pivot
// by moving it to a[r] and reusing the same Lomuto partition.
int partitionMedian3(vector<int>& a, int l, int r) {
    int m = l + (r - l) / 2;
    if (a[m] < a[l]) swap(a[m], a[l]);
    if (a[r] < a[l]) swap(a[r], a[l]);
    if (a[r] < a[m]) swap(a[r], a[m]);
    swap(a[m], a[r]); // median now at a[r]
    return partitionLast(a, l, r);
}
void quickMedian3(vector<int>& a, int l, int r) {
    if (l >= r) return;
    int p = partitionMedian3(a, l, r);
    quickMedian3(a, l, p - 1); quickMedian3(a, p + 1, r);
}
vector<int> makeData(int n, const string& kind, mt19937& rng) {
    vector<int> a(n); iota(a.begin(), a.end(), 1);
    if (kind == "random") shuffle(a.begin(), a.end(), rng);
    else if (kind == "reversed") reverse(a.begin(), a.end());
    return a;
}
template <typename F>
double medianMs(F fn, const vector<int>& base, bool& ok) {
    vector<double> ts;
    for (int trial = 0; trial < 5; trial++) {
        vector<int> data = base;
        auto t0 = Clock::now(); fn(data); auto t1 = Clock::now();
        ok = is_sorted(data.begin(), data.end());
        ts.push_back(chrono::duration<double, milli>(t1 - t0).count());
    }
    sort(ts.begin(), ts.end());
    return ts[2]; // median of 5
}
int main() {
    mt19937 rng(42);
    cout << "pivot,input_type,n,median_ms_of_5,correct\n";
    for (int n : {10000, 50000}) {
        for (const string& kind : {"random", "sorted", "reversed"}) {
            vector<int> base = makeData(n, kind, rng);
            bool ok = false;
            // Last-element pivot is O(n^2) with recursion depth n on
            // sorted/reversed input, so only run it at n=10000 there.
            if (n == 10000 || kind == "random") {
                double t = medianMs([](vector<int>& a){ quickLast(a, 0, (int)a.size()-1); }, base, ok);
                cout << "last-element," << kind << "," << n << "," << t << "," << ok << "\n";
            }
            double t = medianMs([](vector<int>& a){ quickMedian3(a, 0, (int)a.size()-1); }, base, ok);
            cout << "median-of-three," << kind << "," << n << "," << t << "," << ok << "\n";
        }
    }
    return 0;
}
