#include <iostream>
#include <cuda_runtime.h>
using namespace std;

#define N 2

__global__ void add(int *a, int *b, int *c, int n) {
    int i = threadIdx.x;
    if (i < n)
        c[i] = a[i] + b[i];
}

__global__ void multiply(int *a, int *b, int *c) {
    int row = threadIdx.y;
    int col = threadIdx.x;

    int sum = 0;
    for (int k = 0; k < N; k++)
        sum += a[row * N + k] * b[k * N + col];

    c[row * N + col] = sum;
}

int main() {
    // Vector Addition
    int n = 5, size = n * sizeof(int);
    int a[] = {1, 2, 3, 4, 5};
    int b[] = {10, 20, 30, 40, 50};
    int c[5];

    int *d_a, *d_b, *d_c;

    cudaMalloc(&d_a, size);
    cudaMalloc(&d_b, size);
    cudaMalloc(&d_c, size);

    cudaMemcpy(d_a, a, size, cudaMemcpyHostToDevice);
    cudaMemcpy(d_b, b, size, cudaMemcpyHostToDevice);

    add<<<1, 5>>>(d_a, d_b, d_c, n);

    cudaMemcpy(c, d_c, size, cudaMemcpyDeviceToHost);

    cout << "Vector Addition: ";
    for (int i = 0; i < n; i++)
        cout << c[i] << " ";
    cout << endl;

    cudaFree(d_a);
    cudaFree(d_b);
    cudaFree(d_c);

    // Matrix Multiplication
    int mSize = N * N * sizeof(int);

    int x[N][N] = {{1, 2}, {3, 4}};
    int y[N][N] = {{5, 6}, {7, 8}};
    int z[N][N];

    int *d_x, *d_y, *d_z;

    cudaMalloc(&d_x, mSize);
    cudaMalloc(&d_y, mSize);
    cudaMalloc(&d_z, mSize);

    cudaMemcpy(d_x, x, mSize, cudaMemcpyHostToDevice);
    cudaMemcpy(d_y, y, mSize, cudaMemcpyHostToDevice);

    multiply<<<1, dim3(N, N)>>>(d_x, d_y, d_z);

    cudaMemcpy(z, d_z, mSize, cudaMemcpyDeviceToHost);

    cout << "\nMatrix Multiplication:" << endl;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cout << z[i][j] << " ";
        cout << endl;
    }

    cudaFree(d_x);
    cudaFree(d_y);
    cudaFree(d_z);

    return 0;
}

//

#include <iostream>
using namespace std;

#define N 2

int main() {
    int a[N][N] = {{1, 2}, {3, 4}};
    int b[N][N] = {{5, 6}, {7, 8}};
    int add[N][N], mul[N][N];

    // Matrix Addition
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            add[i][j] = a[i][j] + b[i][j];
        }
    }

    // Matrix Multiplication
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            mul[i][j] = 0;
            for (int k = 0; k < N; k++) {
                mul[i][j] += a[i][k] * b[k][j];
            }
        }
    }

    cout << "Matrix Addition:\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cout << add[i][j] << " ";
        cout << endl;
    }

    cout << "\nMatrix Multiplication:\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cout << mul[i][j] << " ";
        cout << endl;
    }

    return 0;
}