#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

// Sequential Bubble Sort
void sequentialBubbleSort(vector<int>& arr) {
    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// Parallel Bubble Sort using Odd-Even Method
void parallelBubbleSort(vector<int>& arr) {
    int n = arr.size();

    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) {
            #pragma omp parallel for
            for (int j = 0; j < n - 1; j += 2) {
                if (arr[j] > arr[j + 1]) {
                    swap(arr[j], arr[j + 1]);
                }
            }
        } else {
            #pragma omp parallel for
            for (int j = 1; j < n - 1; j += 2) {
                if (arr[j] > arr[j + 1]) {
                    swap(arr[j], arr[j + 1]);
                }
            }
        }
    }
}

// Merge function
void merge(vector<int>& arr, int left, int mid, int right) {
    vector<int> temp;
    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp.push_back(arr[i]);
            i++;
        } else {
            temp.push_back(arr[j]);
            j++;
        }
    }

    while (i <= mid) {
        temp.push_back(arr[i]);
        i++;
    }

    while (j <= right) {
        temp.push_back(arr[j]);
        j++;
    }

    for (int k = left; k <= right; k++) {
        arr[k] = temp[k - left];
    }
}

// Sequential Merge Sort
void sequentialMergeSort(vector<int>& arr, int left, int right) {
    if (left >= right)
        return;

    int mid = (left + right) / 2;

    sequentialMergeSort(arr, left, mid);
    sequentialMergeSort(arr, mid + 1, right);

    merge(arr, left, mid, right);
}

// Parallel Merge Sort
void parallelMergeSort(vector<int>& arr, int left, int right) {
    if (left >= right)
        return;

    int mid = (left + right) / 2;

    #pragma omp parallel sections
    {
        #pragma omp section
        {
            parallelMergeSort(arr, left, mid);
        }

        #pragma omp section
        {
            parallelMergeSort(arr, mid + 1, right);
        }
    }

    merge(arr, left, mid, right);
}

// Print array
void printArray(vector<int> arr) {
    for (int x : arr) {
        cout << x << " ";
    }
    cout << endl;
}

int main() {
    vector<int> arr = {64, 34, 25, 12, 22, 11, 90, 45, 78, 10};

    vector<int> arr1 = arr;
    vector<int> arr2 = arr;
    vector<int> arr3 = arr;
    vector<int> arr4 = arr;

    double start, end;

    cout << "Original Array: ";
    printArray(arr);

    start = omp_get_wtime();
    sequentialBubbleSort(arr1);
    end = omp_get_wtime();

    cout << "\nSequential Bubble Sort: ";
    printArray(arr1);
    cout << "Time: " << end - start << " seconds" << endl;

    start = omp_get_wtime();
    parallelBubbleSort(arr2);
    end = omp_get_wtime();

    cout << "\nParallel Bubble Sort: ";
    printArray(arr2);
    cout << "Time: " << end - start << " seconds" << endl;

    start = omp_get_wtime();
    sequentialMergeSort(arr3, 0, arr3.size() - 1);
    end = omp_get_wtime();

    cout << "\nSequential Merge Sort: ";
    printArray(arr3);
    cout << "Time: " << end - start << " seconds" << endl;

    start = omp_get_wtime();
    parallelMergeSort(arr4, 0, arr4.size() - 1);
    end = omp_get_wtime();

    cout << "\nParallel Merge Sort: ";
    printArray(arr4);
    cout << "Time: " << end - start << " seconds" << endl;

    return 0;
}