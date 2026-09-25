#include <stdio.h>
#include <stdlib.h>

// Linear Heap Allocation: Time O(n), Auxiliary Space O(n)
int* allocateLinearBuffer(int n) {
    int *buffer = (int*)malloc(n * sizeof(int));
    if (buffer == NULL) return NULL;

    for (int i = 0; i < n; i++) {
        buffer[i] = i;
    }
    return buffer;
}

// Quadratic Heap Allocation: Time O(n^2), Auxiliary Space O(n^2)
int** allocateQuadraticMatrix(int n) {
    int **matrix = (int**)malloc(n * sizeof(int*));
    if (matrix == NULL) return NULL;

    for (int i = 0; i < n; i++) {
        matrix[i] = (int*)malloc(n * sizeof(int));
        for (int j = 0; j < n; j++) {
            matrix[i][j] = i + j;
        }
    }
    return matrix;
}

int main() {
    int n = 100;

    // O(n) Space: n * 4 bytes
    int *linearArr = allocateLinearBuffer(n);
    printf("1D Array (O(n) Space):      %zu bytes allocated\n", n * sizeof(int));

    // O(n^2) Space: n pointers + n * n * 4 bytes
    int **matrix2D = allocateQuadraticMatrix(n);
    size_t matrixBytes = (n * sizeof(int*)) + (n * n * sizeof(int));
    printf("2D Matrix (O(n^2) Space):   %zu bytes allocated\n", matrixBytes);

    // Free allocated memory
    free(linearArr);
    for (int i = 0; i < n; i++) {
        free(matrix2D[i]);
    }
    free(matrix2D);

    return 0;
}
