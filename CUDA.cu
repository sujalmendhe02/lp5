%%writefile cuda.cu
#include <iostream>
#include <cuda_runtime.h>
using namespace std;

__global__ void vectorAdd(int *a, int *b, int *c) {

    int i = threadIdx.x;

    c[i] = a[i] + b[i];
}

void runVectorAddition() {

    int a[5] = {1, 2, 3, 4, 5};
    int b[5] = {5, 4, 3, 2, 1};
    int c[5];

    int *d_a, *d_b, *d_c;

    cudaMalloc((void**)&d_a, 5 * sizeof(int));
    cudaMalloc((void**)&d_b, 5 * sizeof(int));
    cudaMalloc((void**)&d_c, 5 * sizeof(int));

    cudaMemcpy(d_a, a, 5 * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_b, b, 5 * sizeof(int), cudaMemcpyHostToDevice);

    vectorAdd<<<1,5>>>(d_a, d_b, d_c);

    cudaMemcpy(c, d_c, 5 * sizeof(int), cudaMemcpyDeviceToHost);

    cout << "Vector Addition:\n";

    for(int i = 0; i < 5; i++) {
        cout << c[i] << " ";
    }

    cout << endl;

    cudaFree(d_a);
    cudaFree(d_b);
    cudaFree(d_c);
}

__global__ void matrixMul(int A[2][2], int B[2][2], int C[2][2]) {

    int row = threadIdx.y;
    int col = threadIdx.x;

    C[row][col] = 0;

    for(int k = 0; k < 2; k++) {
        C[row][col] += A[row][k] * B[k][col];
    }
}

void runMatrixMultiplication() {

    int A[2][2] = {{1,2},{3,4}};
    int B[2][2] = {{5,6},{7,8}};
    int C[2][2];

    int (*d_A)[2], (*d_B)[2], (*d_C)[2];

    int size = 2 * 2 * sizeof(int);

    cudaMalloc((void**)&d_A, size);
    cudaMalloc((void**)&d_B, size);
    cudaMalloc((void**)&d_C, size);

    cudaMemcpy(d_A, A, size, cudaMemcpyHostToDevice);
    cudaMemcpy(d_B, B, size, cudaMemcpyHostToDevice);

    dim3 threads(2,2);

    matrixMul<<<1, threads>>>(d_A, d_B, d_C);

    cudaMemcpy(C, d_C, size, cudaMemcpyDeviceToHost);

    cout << "\nMatrix Multiplication:\n";

    for(int i = 0; i < 2; i++) {

        for(int j = 0; j < 2; j++) {
            cout << C[i][j] << " ";
        }

        cout << endl;
    }

    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);
}

int main() {

    runVectorAddition();

    runMatrixMultiplication();

    return 0;
}

//nvcc CUDA.cu -o output
//./output