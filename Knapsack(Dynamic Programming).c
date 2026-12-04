
#include <stdio.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

int main() {
    int n, W;

    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter knapsack capacity: ");
    scanf("%d", &W);

    int wt[n], val[n];

    for(int i = 0; i < n; i++) {
        printf("Enter weight and profit of item %d: ", i+1);
        scanf("%d %d", &wt[i], &val[i]);
    }

    int dp[n+1][W+1];

    for(int i = 0; i <= n; i++) {
        for(int w = 0; w <= W; w++) {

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

    printf("\nDP Maximum Profit: %d\n",
           dp[n][W]);

    printf("Selected Items: ");

    int w = W;

    for(int i = n; i > 0; i--) {
        if(dp[i][w] != dp[i-1][w]) {
            printf("%d ", i);
            w -= wt[i-1];
        }
    }

    printf("\n");

    return 0;
}
