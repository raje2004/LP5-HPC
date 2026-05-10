#include <iostream>
#include <vector>
#include <chrono>
#include <omp.h>

using namespace std;
using namespace chrono;

// Sequential Bubble Sort
void bubbleSortSequential(vector<int>& arr, int n) {

    for (int i = 0; i < n - 1; i++) {

        for (int j = 0; j < n - i - 1; j++) {

            if (arr[j] > arr[j + 1]) {

                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// Parallel Bubble Sort using OpenMP
void bubbleSortParallel(vector<int>& arr, int n) {

    bool sorted = false;

    while (!sorted) {

        sorted = true;

        // Even phase
        #pragma omp parallel for shared(arr, sorted)
        for (int i = 0; i < n - 1; i += 2) {

            if (arr[i] > arr[i + 1]) {

                swap(arr[i], arr[i + 1]);

                sorted = false;
            }
        }

        // Odd phase
        #pragma omp parallel for shared(arr, sorted)
        for (int i = 1; i < n - 1; i += 2) {

            if (arr[i] > arr[i + 1]) {

                swap(arr[i], arr[i + 1]);

                sorted = false;
            }
        }
    }
}

// Print Array
void printArray(vector<int>& arr) {

    for (int num : arr) {
        cout << num << " ";
    }

    cout << endl;
}

int main() {

    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);

    // Random array generation
    for (int i = 0; i < n; i++) {

        arr[i] = rand() % 100;
    }

    vector<int> arrCopy = arr;

    cout << "\nOriginal Array:\n";
    printArray(arr);

    // Sequential Bubble Sort
    auto start = high_resolution_clock::now();

    bubbleSortSequential(arr, n);

    auto end = high_resolution_clock::now();

    auto duration =
        duration_cast<microseconds>(end - start);

    cout << "\nSequential Bubble Sort:\n";
    printArray(arr);

    cout << "Time Taken: "
         << duration.count()
         << " microseconds\n";

    // Parallel Bubble Sort
    arr = arrCopy;

    start = high_resolution_clock::now();

    bubbleSortParallel(arr, n);

    end = high_resolution_clock::now();

    duration =
        duration_cast<microseconds>(end - start);

    cout << "\nParallel Bubble Sort:\n";
    printArray(arr);

    cout << "Time Taken: "
         << duration.count()
         << " microseconds\n";

    return 0;
}