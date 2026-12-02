// Lab 12 - Task 3: Insertion Sort (key + right shifts)
// A comparison is every evaluation of arr[j] > key (including the failing one).
// A shift is copying arr[j] to arr[j + 1]; placing the key is NOT a shift.
#include <iostream>
using namespace std;

long long comps = 0, shifts = 0;

void printArray(const int arr[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) cout << arr[i] << (i < n - 1 ? ", " : "");
    cout << "}";
}

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        cout << "  i = " << i << ", key = " << key << ", shifted:";
        bool any = false;
        // j >= 0 is checked FIRST so arr[-1] is never read
        while (j >= 0) {
            comps++;
            if (arr[j] > key) {                  // strict > keeps equal keys in order
                cout << " " << arr[j];
                arr[j + 1] = arr[j];
                shifts++;
                any = true;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;                        // drop key into the gap
        if (!any) cout << " none";
        cout << " -> "; printArray(arr, n); cout << "\n";
    }
}

void run(const char* label, const int src[], int n) {
    int arr[10];
    for (int i = 0; i < n; i++) arr[i] = src[i];
    comps = shifts = 0;
    cout << label << " "; printArray(arr, n); cout << "\n";
    insertionSort(arr, n);
    cout << "  Result: "; printArray(arr, n);
    cout << " | comparisons = " << comps << ", shifts = " << shifts << "\n\n";
}

int main() {
    int mixed[]   = {6, 2, 4, 5, 1};
    int sorted[]  = {1, 2, 4, 5, 6};
    int reverse[] = {6, 5, 4, 2, 1};
    int nearly[]  = {1, 2, 4, 3, 5};
    cout << "===== TASK 3: INSERTION SORT =====\n\n";
    run("Mixed",          mixed,   5);
    run("Sorted",         sorted,  5);
    run("Reverse sorted", reverse, 5);
    run("Nearly sorted",  nearly,  5);
    return 0;
}
