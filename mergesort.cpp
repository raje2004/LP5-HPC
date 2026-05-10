#include <iostream>
#include <vector>
#include <chrono>
#include <omp.h>

using namespace std;
using namespace chrono;

// Merge Function
void merge(vector<int>& arr, int start, int mid, int end) {

    vector<int> left(
        arr.begin() + start,
        arr.begin() + mid + 1
    );

    vector<int> right(
        arr.begin() + mid + 1,
        arr.begin() + end + 1
    );

    int i = 0;
    int j = 0;
    int k = start;

    while (i < left.size() && j < right.size()) {

        if (left[i] <= right[j]) {

            arr[k++] = left[i++];

        } else {

            arr[k++] = right[j++];
        }
    }

    while (i < left.size()) {

        arr[k++] = left[i++];
    }

    while (j < right.size()) {

        arr[k++] = right[j++];
    }
}

// Sequential Merge Sort
void mergeSortSequential(vector<int>& arr,
                         int start,
                         int end) {

    if (start < end) {

        int mid = start + (end - start) / 2;

        mergeSortSequential(arr, start, mid);

        mergeSortSequential(arr, mid + 1, end);

        merge(arr, start, mid, end);
    }
}

// Parallel Merge Sort using OpenMP
void mergeSortParallel(vector<int>& arr,
                       int start,
                       int end) {

    if (start < end) {

        int mid = start + (end - start) / 2;

        #pragma omp parallel sections
        {

            #pragma omp section
            mergeSortParallel(arr, start, mid);

            #pragma omp section
            mergeSortParallel(arr, mid + 1, end);
        }

        merge(arr, start, mid, end);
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

    // Sequential Merge Sort
    auto start = high_resolution_clock::now();

    mergeSortSequential(arr, 0, n - 1);

    auto end = high_resolution_clock::now();

    auto duration =
        duration_cast<microseconds>(end - start);

    cout << "\nSequential Merge Sort:\n";
    printArray(arr);

    cout << "Time Taken: "
         << duration.count()
         << " microseconds\n";

    // Parallel Merge Sort
    arr = arrCopy;

    start = high_resolution_clock::now();

    mergeSortParallel(arr, 0, n - 1);

    end = high_resolution_clock::now();

    duration =
        duration_cast<microseconds>(end - start);

    cout << "\nParallel Merge Sort:\n";
    printArray(arr);

    cout << "Time Taken: "
         << duration.count()
         << " microseconds\n";

    return 0;
}

// n = 100000
