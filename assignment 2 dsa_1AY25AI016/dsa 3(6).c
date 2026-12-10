
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

struct Node
{
    int vertex;
    struct Node *next;
};

struct Node *head[MAX];
int visited[MAX];
int n;


void addEdge(int u, int v)
{
    struct Node *temp, *newnode;

    newnode = (struct Node *)malloc(sizeof(struct Node));
    newnode->vertex = v;
    newnode->next = NULL;

    if (head[u] == NULL)
        head[u] = newnode;
    else
    {
        temp = head[u];

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newnode;
    }
}


void dfs(int v)
{
    struct Node *temp;

    visited[v] = 1;
    printf("%d ", v);

    temp = head[v];

    while (temp != NULL)
    {
        if (!visited[temp->vertex])
            dfs(temp->vertex);

        temp = temp->next;
    }
}


void bfs(int start)
{
    int queue[MAX], front = 0, rear = 0;
    int v;
    struct Node *temp;

    for (v = 0; v < n; v++)
        visited[v] = 0;

    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear)
    {
        v = queue[front++];
        printf("%d ", v);

        temp = head[v];

        while (temp != NULL)
        {
            if (!visited[temp->vertex])
            {
                visited[temp->vertex] = 1;
                queue[rear++] = temp->vertex;
            }

            temp = temp->next;
        }
    }
}


void connected()
{
    int i, count = 0;

    for (i = 0; i < n; i++)
        visited[i] = 0;

    printf("\nConnected Components:\n");

    for (i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            count++;
            printf("Component %d: ", count);
            dfs(i);
            printf("\n");
        }
    }

    printf("Total components = %d\n", count);
}


void dfsTree(int v, int *edges)
{
    struct Node *temp;

    visited[v] = 1;
    temp = head[v];

    while (temp != NULL)
    {
        if (!visited[temp->vertex])
        {
            printf("%d - %d\n", v, temp->vertex);
            (*edges)++;
            dfsTree(temp->vertex, edges);
        }

        temp = temp->next;
    }
}


void bfsTree(int start, int *edges)
{
    int queue[MAX], front = 0, rear = 0;
    int v;
    struct Node *temp;

    for (v = 0; v < n; v++)
        visited[v] = 0;

    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear)
    {
        v = queue[front++];

        temp = head[v];

        while (temp != NULL)
        {
            if (!visited[temp->vertex])
            {
                visited[temp->vertex] = 1;

                printf("%d - %d\n", v, temp->vertex);
                (*edges)++;

                queue[rear++] = temp->vertex;
            }

            temp = temp->next;
        }
    }
}

int main()
{
    int e, i, u, v, start;
    int dfsEdges = 0, bfsEdges = 0;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter number of edges: ");
    scanf("%d", &e);

    if (n <= 0 || n > MAX || e < 0)
    {
        printf("Invalid input!\n");
        return 0;
    }

    for (i = 0; i < n; i++)
        head[i] = NULL;

    printf("Enter edges:\n");

    for (i = 0; i < e; i++)
    {
        scanf("%d%d", &u, &v);

        if (u < 0 || u >= n || v < 0 || v >= n || u == v)
        {
            printf("Invalid edge!\n");
            i--;
        }
        else
        {
            addEdge(u, v);
            addEdge(v, u);
        }
    }

    printf("Enter starting vertex: ");
    scanf("%d", &start);

    if (start < 0 || start >= n)
    {
        printf("Invalid starting vertex!\n");
        return 0;
    }

    
    for (i = 0; i < n; i++)
        visited[i] = 0;

    printf("\nDFS Traversal: ");
    dfs(start);

    
    printf("\nBFS Traversal: ");
    bfs(start);

    
    connected();

    
    for (i = 0; i < n; i++)
        visited[i] = 0;

    printf("\nDFS Spanning Tree Edges:\n");
    dfsTree(start, &dfsEdges);

    printf("Total DFS tree edges = %d\n", dfsEdges);

    
    printf("\nBFS Spanning Tree Edges:\n");
    bfsTree(start, &bfsEdges);

    printf("Total BFS tree edges = %d\n", bfsEdges);

    if (dfsEdges == n - 1 && bfsEdges == n - 1)
        printf("Both spanning trees have n-1 edges.\n");
    else
        printf("Graph is disconnected; spanning forests have fewer than n-1 edges.\n");

    return 0;
}

