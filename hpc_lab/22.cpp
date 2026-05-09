#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

void bubbleSort(vector<int>& a) {
    for (int i = 0; i < a.size(); i++)
        for (int j = 0; j < a.size() - i - 1; j++)
            if (a[j] > a[j + 1])
                swap(a[j], a[j + 1]);
}

void parallelBubbleSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n; i++) {
        int start = i % 2;
        #pragma omp parallel for
        for (int j = start; j < n - 1; j += 2)
            if (a[j] > a[j + 1])
                swap(a[j], a[j + 1]);
    }
}

void merge(vector<int>& a, int l, int m, int r) {
    vector<int> temp;
    int i = l, j = m + 1;

    while (i <= m && j <= r)
        temp.push_back(a[i] < a[j] ? a[i++] : a[j++]);

    while (i <= m)
        temp.push_back(a[i++]);

    while (j <= r)
        temp.push_back(a[j++]);

    for (int k = l; k <= r; k++)
        a[k] = temp[k - l];
}

void mergeSort(vector<int>& a, int l, int r) {
    if (l >= r) return;

    int m = (l + r) / 2;

    mergeSort(a, l, m);
    mergeSort(a, m + 1, r);

    merge(a, l, m, r);
}

void parallelMergeSort(vector<int>& a, int l, int r) {
    if (l >= r) return;

    int m = (l + r) / 2;

    #pragma omp parallel sections
    {
        #pragma omp section
        parallelMergeSort(a, l, m);

        #pragma omp section
        parallelMergeSort(a, m + 1, r);
    }

    merge(a, l, m, r);
}

void print(vector<int> a) {
    for (int x : a)
        cout << x << " ";
    cout << endl;
}

int main() {
    vector<int> a = {64, 34, 25, 12, 22, 11, 90};

    vector<int> b1 = a, b2 = a, m1 = a, m2 = a;
    double start, end;

    start = omp_get_wtime();
    bubbleSort(b1);
    end = omp_get_wtime();
    cout << "Sequential Bubble Sort: ";
    print(b1);
    cout << "Time: " << end - start << endl;

    start = omp_get_wtime();
    parallelBubbleSort(b2);
    end = omp_get_wtime();
    cout << "Parallel Bubble Sort: ";
    print(b2);
    cout << "Time: " << end - start << endl;

    start = omp_get_wtime();
    mergeSort(m1, 0, m1.size() - 1);
    end = omp_get_wtime();
    cout << "Sequential Merge Sort: ";
    print(m1);
    cout << "Time: " << end - start << endl;

    start = omp_get_wtime();
    parallelMergeSort(m2, 0, m2.size() - 1);
    end = omp_get_wtime();
    cout << "Parallel Merge Sort: ";
    print(m2);
    cout << "Time: " << end - start << endl;

    return 0;
}