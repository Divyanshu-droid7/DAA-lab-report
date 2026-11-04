
#include <stdio.h>

int max(int a, int b)
{
    return (a > b) ? a : b;
}

int main()
{
    int n, W;
    int wt[20], val[20];
    int dp[20][100];
    int i, w;

    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter weights of items:\n");
    for(i = 0; i < n; i++)
    {
        scanf("%d", &wt[i]);
    }

    printf("Enter values of items:\n");
    for(i = 0; i < n; i++)
    {
        scanf("%d", &val[i]);
    }

    printf("Enter capacity of knapsack: ");
    scanf("%d", &W);

    // Initialize DP table
    for(i = 0; i <= n; i++)
    {
        for(w = 0; w <= W; w++)
        {
            if(i == 0 || w == 0)
                dp[i][w] = 0;

            else if(wt[i-1] <= w)
                dp[i][w] = max(
                    val[i-1] + dp[i-1][w-wt[i-1]],
                    dp[i-1][w]
                );

            else
                dp[i][w] = dp[i-1][w];
        }
    }

    printf("\nMaximum Profit = %d\n", dp[n][W]);

    return 0;
}
