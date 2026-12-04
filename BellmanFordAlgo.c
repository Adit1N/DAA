#include<stdio.h>
#define INF 9999

struct Edge {
    int src, dest, weight;
};

int main(){
    int V, E, source; 

    printf("Enter no of Verices: ");
    scanf("%d", &V);

    printf("Enter no of Edges: ");
    scanf("%d", &E);

    struct Edge edge[E]; 

    printf("Enter source, destination and weight:\n");

    for (int i=0; i < E; i++){
        scanf("%d %d %d",
            &edge[i].src,
            &edge[i].dest,
            &edge[i].weight);
    }

    printf("Enter source vertex: ");
    scanf("%d", &source);

    int dist[V];

    for( int i=0; i<V; i++){
        dist[i]=INF;
    
    dist[source] = 0;
    }

    for(int i=0; i < V-1; i++){
        for(int j = 0; j < E; j++){
            int u = edge[j].src;
            int v = edge[j].dest;
            int w = edge[j].src;

            if (dist[u] != INF && dist[u] + w < dist[v]){
                dist[v] = dist[u] + w;
            }
        }
    }

    for (int i =0; i < E; i++){
        int u = edge[i].src;
        int v = edge[i].dest;
        int w = edge[i].weight;

        if (dist[u] != INF && dist[u] + w < dist[v]) {
            printf("Negative Weight Cycle Detected!\n");
            return 0;
        }
    }

    printf("\nVertex\tDistance from source\n");

    for (int i = 0; i < V; i++){
        if (dist[i] == INF)
            printf("%d\tINF\n", i);
        else
            printf("%d\t%d\n", i, dist[i]);
    }

    return 0; 
}