#include <stdio.h>

// Approach A: Constant Time O(1), Space O(1)
long long sumFormula(long long n, int *ops) {
    *ops = 1; // Single arithmetic calculation
    return (n * (n + 1)) / 2;
}

// Approach B: Linear Time O(n), Space O(1)
long long sumLoop(long long n, int *ops) {
    *ops = 0;
    long long total = 0;
    for (int i = 1; i <= n; i++) {
        (*ops)++;
        total += i;
    }
    return total;
}

// Approach C: Quadratic Time O(n^2), Space O(1)
long long sumNestedPairs(long long n, int *ops) {
    *ops = 0;
    long long pairs = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            (*ops)++;
            if (i >= j) {
                pairs++;
            }
        }
    }
    return pairs;
}

int main() {
    int n = 100;
    int ops = 0;

    sumFormula(n, &ops);
    printf("Formula O(1):       %d operation\n", ops);

    sumLoop(n, &ops);
    printf("Single Loop O(n):   %d operations\n", ops);

    sumNestedPairs(n, &ops);
    printf("Nested Loop O(n^2): %d operations\n", ops);

    return 0;
}
