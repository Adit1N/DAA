#include <stdio.h>
#include <limits.h>

int m[20][20];
int s[20][20];

void printParenthesis(int i, int j)
{
    if (i == j)
    {
        printf("A%d", i);
        return;
    }

    printf("(");
    printParenthesis(i, s[i][j]);
    printParenthesis(s[i][j] + 1, j);
    printf(")");
}

int main()
{
    int n, p[20];

    printf("Enter number of matrices: ");
    scanf("%d", &n);

    printf("Enter dimensions array:\n");
    for (int i = 0; i <= n; i++)
        scanf("%d", &p[i]);

    for (int i = 1; i <= n; i++)
        m[i][i] = 0;

    for (int L = 2; L <= n; L++)
    {
        for (int i = 1; i <= n - L + 1; i++)
        {
            int j = i + L - 1;
            m[i][j] = INT_MAX;

            for (int k = i; k < j; k++)
            {
                int cost = m[i][k] +
                           m[k+1][j] +
                           p[i-1] * p[k] * p[j];

                if (cost < m[i][j])
                {
                    m[i][j] = cost;
                    s[i][j] = k;
                }
            }
        }
    }

    printf("\nMinimum number of multiplications: %d",
           m[1][n]);

    printf("\nOptimal Parenthesization: ");
    printParenthesis(1, n);

    printf("\n");

    printf("\nDP Cost Table:\n");
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if (j < i)
                printf("-\t");
            else
                printf("%d\t", m[i][j]);
        }
        printf("\n");
    }

    return 0;
}
