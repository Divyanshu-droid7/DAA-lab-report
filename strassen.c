
#include <stdio.h>

#define MAX 32

void strassen(int A[MAX][MAX], int B[MAX][MAX],
              int C[MAX][MAX], int n)
{
    if(n == 1)
    {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int i, j, k, h = n / 2;

    int A11[MAX][MAX], A12[MAX][MAX];
    int A21[MAX][MAX], A22[MAX][MAX];

    int B11[MAX][MAX], B12[MAX][MAX];
    int B21[MAX][MAX], B22[MAX][MAX];

    int M1[MAX][MAX], M2[MAX][MAX];
    int M3[MAX][MAX], M4[MAX][MAX];
    int M5[MAX][MAX], M6[MAX][MAX];
    int M7[MAX][MAX];

    int X[MAX][MAX], Y[MAX][MAX];

    int C11[MAX][MAX], C12[MAX][MAX];
    int C21[MAX][MAX], C22[MAX][MAX];

    // Divide matrices into four parts
    for(i = 0; i < h; i++)
    {
        for(j = 0; j < h; j++)
        {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j+h];
            A21[i][j] = A[i+h][j];
            A22[i][j] = A[i+h][j+h];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j+h];
            B21[i][j] = B[i+h][j];
            B22[i][j] = B[i+h][j+h];
        }
    }

    // M1 = (A11 + A22) * (B11 + B22)
    for(i = 0; i < h; i++)
        for(j = 0; j < h; j++)
        {
            X[i][j] = A11[i][j] + A22[i][j];
            Y[i][j] = B11[i][j] + B22[i][j];
        }
    strassen(X, Y, M1, h);

    // M2 = (A21 + A22) * B11
    for(i = 0; i < h; i++)
        for(j = 0; j < h; j++)
            X[i][j] = A21[i][j] + A22[i][j];
    strassen(X, B11, M2, h);

    // M3 = A11 * (B12 - B22)
    for(i = 0; i < h; i++)
        for(j = 0; j < h; j++)
            Y[i][j] = B12[i][j] - B22[i][j];
    strassen(A11, Y, M3, h);

    // M4 = A22 * (B21 - B11)
    for(i = 0; i < h; i++)
        for(j = 0; j < h; j++)
            Y[i][j] = B21[i][j] - B11[i][j];
    strassen(A22, Y, M4, h);

    // M5 = (A11 + A12) * B22
    for(i = 0; i < h; i++)
        for(j = 0; j < h; j++)
            X[i][j] = A11[i][j] + A12[i][j];
    strassen(X, B22, M5, h);

    // M6 = (A21 - A11) * (B11 + B12)
    for(i = 0; i < h; i++)
        for(j = 0; j < h; j++)
        {
            X[i][j] = A21[i][j] - A11[i][j];
            Y[i][j] = B11[i][j] + B12[i][j];
        }
    strassen(X, Y, M6, h);

    // M7 = (A12 - A22) * (B21 + B22)
    for(i = 0; i < h; i++)
        for(j = 0; j < h; j++)
        {
            X[i][j] = A12[i][j] - A22[i][j];
            Y[i][j] = B21[i][j] + B22[i][j];
        }
    strassen(X, Y, M7, h);

    // Calculate four result matrices
    for(i = 0; i < h; i++)
        for(j = 0; j < h; j++)
        {
            C11[i][j] = M1[i][j] + M4[i][j]
                      - M5[i][j] + M7[i][j];

            C12[i][j] = M3[i][j] + M5[i][j];

            C21[i][j] = M2[i][j] + M4[i][j];

            C22[i][j] = M1[i][j] - M2[i][j]
                      + M3[i][j] + M6[i][j];
        }

    // Combine four parts into result matrix
    for(i = 0; i < h; i++)
        for(j = 0; j < h; j++)
        {
            C[i][j] = C11[i][j];
            C[i][j+h] = C12[i][j];
            C[i+h][j] = C21[i][j];
            C[i+h][j+h] = C22[i][j];
        }
}

int main()
{
    int A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];
    int n, i, j;

    printf("Enter size of matrix: ");
    scanf("%d", &n);

    if(n < 1 || n > MAX || (n & (n-1)) != 0)
    {
        printf("Size must be a power of 2 (up to 32).");
        return 0;
    }

    printf("Enter first matrix:\n");
    for(i = 0; i < n; i++)
        for(j = 0; j < n; j++)
            scanf("%d", &A[i][j]);

    printf("Enter second matrix:\n");
    for(i = 0; i < n; i++)
        for(j = 0; j < n; j++)
            scanf("%d", &B[i][j]);

    strassen(A, B, C, n);

    printf("Resultant Matrix:\n");
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
            printf("%d ", C[i][j]);

        printf("\n");
    }

    return 0;
}
