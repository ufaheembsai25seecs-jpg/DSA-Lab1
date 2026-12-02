// Lab 12 - Task 1: Bubble Sort (normal and optimized)
// Sorts integers in ascending order. Counts element comparisons and actual swaps.
#include <iostream>
using namespace std;

long long comps = 0, swaps = 0;

void printArray(const int arr[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) cout << arr[i] << (i < n - 1 ? ", " : "");
    cout << "}";
}

// Normal bubble sort: always performs n - 1 passes.
// After pass i, the largest i + 1 elements are fixed at the end,
// so the unsorted portion shrinks to arr[0 .. n-2-i].
void bubbleSort(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            comps++;
            if (arr[j] > arr[j + 1]) {          // strictly greater -> stable
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
                swaps++;
            }
        }
        cout << "  Pass " << pass + 1 << ": "; printArray(arr, n); cout << "\n";
    }
}

// Optimized bubble sort: stops after a pass in which no swap happened,
// because that means every adjacent pair is already in order.
void bubbleSortOptimized(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++) {
            comps++;
            if (arr[j] > arr[j + 1]) {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
                swaps++;
                swapped = true;
            }
        }
        cout << "  Pass " << pass + 1 << ": "; printArray(arr, n); cout << "\n";
        if (!swapped) {
            cout << "  No swaps in pass " << pass + 1
                 << " -> array is sorted, stopping early.\n";
            break;
        }
    }
}

void run(const char* label, void (*sortFn)(int[], int), const int src[], int n) {
    int arr[10];
    for (int i = 0; i < n; i++) arr[i] = src[i];   // fresh copy every run
    comps = swaps = 0;
    cout << label << " on "; printArray(arr, n); cout << "\n";
    sortFn(arr, n);
    cout << "  Result: "; printArray(arr, n);
    cout << " | comparisons = " << comps << ", swaps = " << swaps << "\n\n";
}

int main() {
    int mixed[]  = {6, 2, 4, 5, 1};
    int sorted[] = {1, 2, 4, 5, 6};
    cout << "===== TASK 1: BUBBLE SORT =====\n\n";
    run("Normal bubble sort",    bubbleSort,          mixed, 5);
    run("Optimized bubble sort", bubbleSortOptimized, mixed, 5);
    run("Normal bubble sort",    bubbleSort,          sorted, 5);
    run("Optimized bubble sort", bubbleSortOptimized, sorted, 5);
    return 0;
}
