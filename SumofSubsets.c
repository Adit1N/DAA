
#include <stdio.h>

int w[100], x[100], n, target;

void sumOfSubsets(int i, int sum, int remaining)
{
    if (sum == target)
    {
        printf("{ ");
        for (int j = 0; j < n; j++)
            if (x[j])
                printf("%d ", w[j]);
        printf("}\n");
        return;
    }

    if (i == n || sum > target || sum + remaining < target)
        return;

    x[i] = 1;
    sumOfSubsets(i + 1, sum + w[i],
                 remaining - w[i]);

    x[i] = 0;
    sumOfSubsets(i + 1, sum,
                 remaining - w[i]);
}

int main()
{
    int total = 0;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements in ascending order:\n");
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &w[i]);
        total += w[i];
    }

    printf("Enter target sum: ");
    scanf("%d", &target);

    printf("Subsets with sum %d:\n", target);

    sumOfSubsets(0, 0, total);

    return 0;
}
