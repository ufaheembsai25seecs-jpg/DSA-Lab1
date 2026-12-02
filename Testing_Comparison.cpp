// Lab 12 - Testing and Comparison
// Runs every algorithm on a FRESH copy of each test input, verifies ascending
// order and unchanged value frequencies, and prints a comparison-count table.
// Only data-value comparisons are counted (no index checks / loop conditions).
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

long long comps, moves;   // moves = swaps (or shifts for insertion sort)

void bubbleSort(int a[], int n) {
    for (int p = 0; p < n - 1; p++)
        for (int j = 0; j < n - 1 - p; j++) {
            comps++;
            if (a[j] > a[j + 1]) { int t = a[j]; a[j] = a[j + 1]; a[j + 1] = t; moves++; }
        }
}
void bubbleSortOptimized(int a[], int n) {
    for (int p = 0; p < n - 1; p++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - p; j++) {
            comps++;
            if (a[j] > a[j + 1]) {
                int t = a[j]; a[j] = a[j + 1]; a[j + 1] = t; moves++; swapped = true;
            }
        }
        if (!swapped) break;
    }
}
void selectionSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++) { comps++; if (a[j] < a[m]) m = j; }
        if (m != i) { int t = a[i]; a[i] = a[m]; a[m] = t; moves++; }
    }
}
void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0) {
            comps++;
            if (a[j] > key) { a[j + 1] = a[j]; moves++; j--; }
            else break;
        }
        a[j + 1] = key;
    }
}
int partition(int a[], int low, int high) {
    int pivot = a[high], i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        comps++;
        if (a[j] <= pivot) { i++; int t = a[i]; a[i] = a[j]; a[j] = t; moves++; }
    }
    int t = a[i + 1]; a[i + 1] = a[high]; a[high] = t; moves++;
    return i + 1;
}
void quickSort(int a[], int low, int high) {
    if (low < high) {
        int p = partition(a, low, high);
        quickSort(a, low, p - 1);
        quickSort(a, p + 1, high);
    }
}
void quickSortWrapper(int a[], int n) { quickSort(a, 0, n - 1); }

bool isAscending(const int a[], int n) {
    for (int i = 0; i + 1 < n; i++) if (a[i] > a[i + 1]) return false;
    return true;
}
// same multiset of values: every value of src occurs equally often in out
bool sameFrequencies(const int src[], const int out[], int n) {
    for (int i = 0; i < n; i++) {
        int c1 = 0, c2 = 0;
        for (int k = 0; k < n; k++) { if (src[k] == src[i]) c1++; if (out[k] == src[i]) c2++; }
        if (c1 != c2) return false;
    }
    return true;
}
string show(const int a[], int n) {
    string s = "{";
    for (int i = 0; i < n; i++) s += to_string(a[i]) + (i < n - 1 ? ", " : "");
    return s + "}";
}

struct Algo { const char* name; void (*fn)(int[], int); };
struct Test { const char* name; int data[5]; int n; };

int main() {
    Algo algos[] = { {"Bubble (normal)", bubbleSort},
                     {"Bubble (optimized)", bubbleSortOptimized},
                     {"Selection", selectionSort},
                     {"Insertion", insertionSort},
                     {"Quick (Lomuto)", quickSortWrapper} };
    Test tests[] = { {"Mixed order", {6, 2, 4, 5, 1}, 5},
                     {"Already sorted", {1, 2, 4, 5, 6}, 5},
                     {"Reverse sorted", {6, 5, 4, 2, 1}, 5},
                     {"Repeated/negative", {4, -1, 4, 2, -1}, 5},
                     {"Single element", {7}, 1}, {"Empty (n = 0)", {0}, 0} };
    const char* moveName[] = {"swaps", "swaps", "swaps", "shifts", "swaps"};

    cout << "===== TESTING: ALL ALGORITHMS ON FRESH COPIES =====\n\n";
    bool allOk = true;
    for (int t = 0; t < 6; t++) {
        cout << tests[t].name << " " << show(tests[t].data, tests[t].n) << "\n";
        for (int a = 0; a < 5; a++) {
            // valid allocation even when the logical size n is 0
            int* arr = new int[tests[t].n > 0 ? tests[t].n : 1];
            for (int i = 0; i < tests[t].n; i++) arr[i] = tests[t].data[i];
            comps = moves = 0;
            algos[a].fn(arr, tests[t].n);
            bool ok = isAscending(arr, tests[t].n)
                   && sameFrequencies(tests[t].data, arr, tests[t].n);
            allOk = allOk && ok;
            cout << "  " << left << setw(20) << algos[a].name
                 << setw(20) << show(arr, tests[t].n)
                 << "comparisons = " << setw(3) << comps
                 << setw(7) << moveName[a] << "= " << setw(3) << moves
                 << (ok ? "PASS" : "FAIL") << "\n";
            delete[] arr;
        }
        cout << "\n";
    }
    cout << "All tests " << (allOk ? "PASSED" : "FAILED") << "\n\n";

    cout << "===== ELEMENT-COMPARISON COUNTS (n = 5) =====\n";
    cout << left << setw(20) << "Algorithm" << setw(8) << "Mixed"
         << setw(8) << "Sorted" << "Reverse\n";
    for (int a = 0; a < 5; a++) {
        cout << setw(20) << algos[a].name;
        for (int t = 0; t < 3; t++) {
            int arr[5];
            for (int i = 0; i < 5; i++) arr[i] = tests[t].data[i];
            comps = moves = 0;
            algos[a].fn(arr, 5);
            cout << setw(8) << comps;
        }
        cout << "\n";
    }
    return 0;
}
