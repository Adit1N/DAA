#include <stdio.h>
#include <limits.h>

int main()
{
    int n, p[100];
    int dp[100][100];
    int split[100][100];

    printf("Enter number of matrices: ");
    scanf("%d", &n);

    printf("Enter %d dimensions:\n", n + 1);
    for (int i = 0; i <= n; i++)
    {
        scanf("%d", &p[i]);
    }

    for (int i = 1; i <= n; i++)
    {
        dp[i][i] = 0;
    }

    for (int len = 2; len <= n; len++)
    {
        for (int i = 1; i <= n - len + 1; i++)
        {
            int j = i + len - 1;
            dp[i][j] = INT_MAX;

            for (int k = i; k < j; k++)
            {
                int cost = dp[i][k] +
                           dp[k + 1][j] +
                           p[i - 1] * p[k] * p[j];

                if (cost < dp[i][j])
                {
                    dp[i][j] = cost;
                    split[i][j] = k;
                }
            }
        }
    }

    printf("\nMinimum number of scalar multiplications: %d\n",
           dp[1][n]);

    printf("\nDP Cost Table:\n");
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if (j < i)
                printf("-\t");
            else
                printf("%d\t", dp[i][j]);
        }
        printf("\n");
    }

    return 0;
}
