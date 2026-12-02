// Lab 12 - Task 4: Quick Sort with Lomuto partitioning (pivot = arr[high])
// Counts comparisons of arr[j] with the pivot.
#include <iostream>
using namespace std;

long long comps = 0;
bool traceFirst = false;    // print i/j steps for the first partition only
int  arrSize = 0;

void printArray(const int arr[], int n, int mark = -1) {
    cout << "{";
    for (int i = 0; i < n; i++) {
        if (i == mark) cout << "[" << arr[i] << "]";   // [x] = pivot fixed in final place
        else cout << arr[i];
        if (i < n - 1) cout << ", ";
    }
    cout << "}";
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    if (traceFirst)
        cout << "  First partition: low = " << low << ", high = " << high
             << ", pivot = " << pivot << ", i = " << i << "\n";
    for (int j = low; j <= high - 1; j++) {
        comps++;
        if (arr[j] <= pivot) {
            i++;
            int t = arr[i]; arr[i] = arr[j]; arr[j] = t;
            if (traceFirst) {
                cout << "    j = " << j << ": " << arr[i] << " <= " << pivot
                     << " -> i = " << i << ", swap arr[" << i << "] and arr[" << j << "]: ";
                printArray(arr, arrSize); cout << "\n";
            }
        } else if (traceFirst) {
            cout << "    j = " << j << ": " << arr[j] << " >  " << pivot
                 << " -> no change (i = " << i << ")\n";
        }
    }
    int t = arr[i + 1]; arr[i + 1] = arr[high]; arr[high] = t;
    if (traceFirst) {
        cout << "    swap arr[" << i + 1 << "] with arr[high=" << high
             << "], return " << i + 1 << "\n";
        traceFirst = false;
    }
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {                           // 0 or 1 element -> nothing to do
        int p = partition(arr, low, high);
        cout << "  Partition [" << low << ".." << high << "]: ";
        printArray(arr, arrSize, p);
        cout << " pivot = " << arr[p] << ", index = " << p
             << ", recurse [" << low << ".." << p - 1 << "] and ["
             << p + 1 << ".." << high << "]\n";
        quickSort(arr, low, p - 1);             // pivot excluded from both calls
        quickSort(arr, p + 1, high);
    }
}

void run(const char* label, const int src[], int n, bool trace = false) {
    int* arr = new int[n > 0 ? n : 1];          // valid allocation even for n = 0
    for (int i = 0; i < n; i++) arr[i] = src[i];
    comps = 0; arrSize = n; traceFirst = trace;
    cout << label << " "; printArray(arr, n); cout << "\n";
    quickSort(arr, 0, n - 1);
    cout << "  Result: "; printArray(arr, n);
    cout << " | comparisons = " << comps << "\n\n";
    delete[] arr;
}

int main() {
    int a[] = {6, 2, 4, 5, 3};
    int s[] = {1, 2, 3, 4, 5};
    int r[] = {5, 4, 3, 2, 1};
    int e[] = {3, 3, 3, 3, 3};
    cout << "===== TASK 4: QUICK SORT (LOMUTO) =====\n\n";
    run("Trace", a, 5, true);
    run("Sorted", s, 5);
    run("Reverse sorted", r, 5);
    run("All equal", e, 5);
    return 0;
}
