
#include <stdio.h>

#define N 5
#define INF 9999

int graph[N][N] = {
    {0, 2, 0, 6, 0},
    {2, 0, 3, 8, 5},
    {0, 3, 0, 0, 7},
    {6, 8, 0, 0, 9},
    {0, 5, 7, 9, 0}
};

// Dijkstra's Shortest Path Algorithm
void dijkstra(int source)
{
    int dist[N], visited[N] = {0};

    for (int i = 0; i < N; i++)
        dist[i] = INF;

    dist[source] = 0;

    for (int count = 0; count < N - 1; count++)
    {
        int min = INF, u = -1;

        for (int i = 0; i < N; i++)
        {
            if (!visited[i] && dist[i] < min)
            {
                min = dist[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        for (int v = 0; v < N; v++)
        {
            if (!visited[v] && graph[u][v] &&
                dist[u] + graph[u][v] < dist[v])
            {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    printf("\nShortest Path Routing (Dijkstra)\n");

    for (int i = 0; i < N; i++)
        printf("Router %d : Cost = %d\n", i, dist[i]);
}

// RIP Simulation using Hop Count
void rip()
{
    int dist[N][N];

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            dist[i][j] = (i == j) ? 0 :
                         (graph[i][j] ? 1 : INF);
        }
    }

    for (int k = 0; k < N; k++)
    {
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
            {
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
            }
        }
    }

    printf("\nRIP Routing Table (Hop Count)\n");

    for (int i = 0; i < N; i++)
    {
        printf("Router %d: ", i);

        for (int j = 0; j < N; j++)
            printf("%d ", dist[i][j] > 15 ? 16 : dist[i][j]);

        printf("\n");
    }
}

// OSPF Simulation using Link Cost
void ospf()
{
    printf("\nOSPF Routing Table (Link Cost)\n");

    for (int i = 0; i < N; i++)
    {
        int dist[N], visited[N] = {0};

        for (int j = 0; j < N; j++)
            dist[j] = INF;

        dist[i] = 0;

        for (int count = 0; count < N - 1; count++)
        {
            int min = INF, u = -1;

            for (int j = 0; j < N; j++)
            {
                if (!visited[j] && dist[j] < min)
                {
                    min = dist[j];
                    u = j;
                }
            }

            if (u == -1)
                break;

            visited[u] = 1;

            for (int v = 0; v < N; v++)
            {
                if (!visited[v] && graph[u][v] &&
                    dist[u] + graph[u][v] < dist[v])
                {
                    dist[v] = dist[u] + graph[u][v];
                }
            }
        }

        printf("Router %d: ", i);

        for (int j = 0; j < N; j++)
            printf("%d ", dist[j]);

        printf("\n");
    }
}

int main()
{
    int choice, source;

    while (1)
    {
        printf("\n--- Network Routing Protocols ---\n");
        printf("1. Shortest Path Routing\n");
        printf("2. RIP\n");
        printf("3. OSPF\n");
        printf("4. Exit\n");

        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            return 1;
        }

        switch (choice)
        {
            case 1:
                printf("Enter source router (0-4): ");
                if (scanf("%d", &source) != 1)
                    return 1;

                if (source >= 0 && source < N)
                    dijkstra(source);
                else
                    printf("Invalid router!\n");

                break;

            case 2:
                rip();
                break;

            case 3:
                ospf();
                break;

            case 4:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
