
#include <stdio.h>

#define INF 999

int main()
{
    int n, cost[10][10];
    int dist[10], visited[10];
    int i, j, count, min, next, source;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            scanf("%d", &cost[i][j]);

            if(cost[i][j] == 0 && i != j)
                cost[i][j] = INF;
        }
    }

    printf("Enter source vertex (0 to %d): ", n-1);
    scanf("%d", &source);

    // Initialize distances and visited array
    for(i = 0; i < n; i++)
    {
        dist[i] = cost[source][i];
        visited[i] = 0;
    }

    dist[source] = 0;
    visited[source] = 1;

    // Dijkstra's algorithm
    for(count = 1; count < n; count++)
    {
        min = INF;
        next = -1;

        for(i = 0; i < n; i++)
        {
            if(!visited[i] && dist[i] < min)
            {
                min = dist[i];
                next = i;
            }
        }

        if(next == -1)
            break;

        visited[next] = 1;

        for(i = 0; i < n; i++)
        {
            if(!visited[i] && cost[next][i] != INF &&
               dist[next] + cost[next][i] < dist[i])
            {
                dist[i] = dist[next] + cost[next][i];
            }
        }
    }

    // Display shortest distances
    printf("\nShortest distances from source %d:\n", source);

    for(i = 0; i < n; i++)
    {
        if(dist[i] == INF)
            printf("Vertex %d : Not reachable\n", i);
        else
            printf("Vertex %d : %d\n", i, dist[i]);
    }

    return 0;
}
