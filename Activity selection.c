#include <stdio.h>

int main() {
    int n;

    printf("Enter number of activities: ");
    scanf("%d", &n);

    int start[n], finish[n];

    printf("Enter start times:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &start[i]);

    printf("Enter finish times:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &finish[i]);

    // Activities should be sorted by finish time
    // Example assumes finish times are already sorted.

    printf("\nSelected activities: ");

    int last = 0;
    printf("%d ", 0);

    for (int i = 1; i < n; i++) {
        if (start[i] >= finish[last]) {
            printf("%d ", i);
            last = i;
        }
    }

    return 0;
}