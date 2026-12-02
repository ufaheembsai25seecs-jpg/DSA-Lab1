// Lab 12 - Task 2: Selection Sort
// Counts element comparisons and actual swaps (swap only when needed).
#include <iostream>
using namespace std;

long long comps = 0, swaps = 0;

void printArray(const int arr[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) cout << arr[i] << (i < n - 1 ? ", " : "");
    cout << "}";
}

// At pass i, find the minimum of arr[i .. n-1] and place it at index i.
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            comps++;
            if (arr[j] < arr[minIdx]) minIdx = j;
        }
        if (minIdx != i) {                       // swap only if minimum is elsewhere
            int t = arr[i]; arr[i] = arr[minIdx]; arr[minIdx] = t;
            swaps++;
        }
        cout << "  Pass " << i + 1 << " (min = " << arr[i] << "): ";
        printArray(arr, n); cout << "\n";
    }
}

void run(const int src[], int n) {
    int arr[10];
    for (int i = 0; i < n; i++) arr[i] = src[i];   // fresh copy
    comps = swaps = 0;
    cout << "Selection sort on "; printArray(arr, n); cout << "\n";
    selectionSort(arr, n);
    cout << "  Result: "; printArray(arr, n);
    cout << " | comparisons = " << comps << ", swaps = " << swaps << "\n\n";
}

int main() {
    int mixed[]  = {6, 2, 4, 5, 1};
    int sorted[] = {1, 2, 4, 5, 6};
    cout << "===== TASK 2: SELECTION SORT =====\n\n";
    run(mixed, 5);
    run(sorted, 5);
    return 0;
}
