#include <iostream>
#include <omp.h>
using namespace std;

int main() {
    int arr[] = {10, 20, 5, 40, 15, 30};
    int n = 6;

    int sum = 0;
    int minVal = arr[0];
    int maxVal = arr[0];

    #pragma omp parallel for reduction(+:sum) reduction(min:minVal) reduction(max:maxVal)
    for (int i = 0; i < n; i++) {
        sum += arr[i];

        if (arr[i] < minVal)
            minVal = arr[i];

        if (arr[i] > maxVal)
            maxVal = arr[i];
    }

    float avg = (float)sum / n;

    cout << "Minimum: " << minVal << endl;
    cout << "Maximum: " << maxVal << endl;
    cout << "Sum: " << sum << endl;
    cout << "Average: " << avg << endl;

    return 0;
}