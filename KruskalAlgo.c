#include <stdio.h>

int parent[10];
int find(int i)
{
    while(parent[i] != i)
        i = parent[i];

    return i;
}

void unionSet(int a, int b)
{
    parent[a] = b;
}

int main()
{
    int n, e;
    int u[20], v[20], w[20];
    int i, j, temp;
    int mincost = 0, count = 0;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter number of edges: ");
    scanf("%d", &e);

    printf("Enter edges (u v weight):\n");

    for(i = 0; i < e; i++)
        scanf("%d %d %d", &u[i], &v[i], &w[i]);

    for(i = 0; i < e - 1; i++)
    {
        for(j = 0; j < e - i - 1; j++)
        {
            if(w[j] > w[j + 1])
            {
                temp = w[j];
                w[j] = w[j + 1];
                w[j + 1] = temp;

                temp = u[j];
                u[j] = u[j + 1];
                u[j + 1] = temp;

                temp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = temp;
            }
        }
    }
    for(i = 0; i < n; i++)
        parent[i] = i;

    printf("\nEdges in Minimum Spanning Tree:\n");

    for(i = 0; i < e && count < n - 1; i++)
    {
        int a = find(u[i]);
        int b = find(v[i]);

        if(a != b)
        {
            printf("%d - %d : %d\n", u[i], v[i], w[i]);

            mincost += w[i];
            unionSet(a, b);
            count++;
        }
    }

    if(count == n - 1)
        printf("\nMinimum Cost = %d\n", mincost);
    else
        printf("\nMST not possible. Graph is disconnected.\n");

    return 0;
}