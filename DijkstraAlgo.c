#include <stdio.h>
#define INF 999

int main()
{
    int cost[5][5] = {
        {0, 2, 0, 1, 0},
        {2, 0, 3, 0, 0},
        {0, 3, 0, 4, 1},
        {1, 0, 4, 0, 2},
        {0, 0, 1, 2, 0}
    };

    int dist[5], visited[5] = {0};
    int i, j, min, u;

    for (i = 0; i < 5; i++)
        dist[i] = INF;

    dist[0] = 0;

    for (i = 0; i < 5; i++)
    {
        min = INF;
        u = -1;

        for (j = 0; j < 5; j++)
            if (!visited[j] && dist[j] < min)
                min = dist[j], u = j;

        if (u == -1) break;

        visited[u] = 1;

        for (j = 0; j < 5; j++)
            if (cost[u][j] && !visited[j] &&
                dist[u] + cost[u][j] < dist[j])
                dist[j] = dist[u] + cost[u][j];
    }

    for (i = 0; i < 5; i++)
        printf("Distance to %d = %d\n", i, dist[i]);

    return 0;
}