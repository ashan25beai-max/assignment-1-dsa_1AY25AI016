
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

struct Node
{
    int vertex;
    struct Node *next;
};

struct Node *head[MAX];
int matrix[MAX][MAX];
int n, e = 0, directed;

int IsEmpty()
{
    return e == 0;
}

int Adjacent(int u, int v)
{
    return matrix[u][v];
}

void InsertEdge(int u, int v)
{
    struct Node *temp;

    if (u < 0 || u >= n || v < 0 || v >= n)
    {
        printf("Invalid vertices!\n");
        return;
    }

    if (u == v)
    {
        printf("Self-loops are not allowed!\n");
        return;
    }

    if (matrix[u][v] == 1)
    {
        printf("Duplicate edge not allowed!\n");
        return;
    }

    matrix[u][v] = 1;

    temp = (struct Node *)malloc(sizeof(struct Node));
    temp->vertex = v;
    temp->next = head[u];
    head[u] = temp;

    if (directed == 0)
    {
        matrix[v][u] = 1;

        temp = (struct Node *)malloc(sizeof(struct Node));
        temp->vertex = u;
        temp->next = head[v];
        head[v] = temp;
    }

    e++;
    printf("Edge inserted successfully.\n");
}

void DeleteEdge(int u, int v)
{
    struct Node *temp, *prev;

    if (u < 0 || u >= n || v < 0 || v >= n ||
        matrix[u][v] == 0)
    {
        printf("Edge does not exist!\n");
        return;
    }

    matrix[u][v] = 0;

    prev = NULL;
    temp = head[u];

    while (temp != NULL && temp->vertex != v)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp != NULL)
    {
        if (prev == NULL)
            head[u] = temp->next;
        else
            prev->next = temp->next;

        free(temp);
    }

    if (directed == 0)
    {
        matrix[v][u] = 0;

        prev = NULL;
        temp = head[v];

        while (temp != NULL && temp->vertex != u)
        {
            prev = temp;
            temp = temp->next;
        }

        if (temp != NULL)
        {
            if (prev == NULL)
                head[v] = temp->next;
            else
                prev->next = temp->next;

            free(temp);
        }
    }

    e--;
    printf("Edge deleted successfully.\n");
}

void DisplayMatrix()
{
    int i, j;

    printf("\nAdjacency Matrix:\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%d ", matrix[i][j]);

        printf("\n");
    }
}

void DisplayList()
{
    int i;
    struct Node *temp;

    printf("\nAdjacency Lists:\n");

    for (i = 0; i < n; i++)
    {
        printf("%d -> ", i);

        temp = head[i];

        while (temp != NULL)
        {
            printf("%d -> ", temp->vertex);
            temp = temp->next;
        }

        printf("NULL\n");
    }
}

void DisplayDegree()
{
    int i, j, in, out, degree, sum = 0;

    if (directed == 0)
    {
        printf("\nDegrees:\n");

        for (i = 0; i < n; i++)
        {
            degree = 0;

            for (j = 0; j < n; j++)
                degree += matrix[i][j];

            printf("Degree of %d = %d\n", i, degree);
            sum += degree;
        }

        printf("Sum of degrees = %d\n", sum);
        printf("Sum of degrees / 2 = %d\n", sum / 2);
        printf("Number of edges = %d\n", e);

        if (sum / 2 == e)
            printf("Verification successful.\n");
    }
    else
    {
        printf("\nIn-degree and Out-degree:\n");

        for (i = 0; i < n; i++)
        {
            in = 0;
            out = 0;

            for (j = 0; j < n; j++)
            {
                out += matrix[i][j];
                in += matrix[j][i];
            }

            printf("Vertex %d: In-degree = %d, Out-degree = %d\n",
                   i, in, out);
        }

        printf("Sum of in-degrees = %d\n", e);
        printf("Sum of out-degrees = %d\n", e);
    }
}

void DisplayMemory()
{
    int listNodes;

    if (directed == 0)
        listNodes = 2 * e;
    else
        listNodes = e;

    printf("\nMemory Usage:\n");
    printf("Adjacency Matrix = %d cells\n", n * n);
    printf("Adjacency List = %d head pointers + %d nodes\n",
           n, listNodes);
    printf("Total list storage units = %d\n", n + listNodes);

    if (2 * e < n * n)
        printf("Adjacency List is suitable for sparse graphs.\n");
    else
        printf("Adjacency Matrix may be suitable for dense graphs.\n");
}

int main()
{
    int i, u, v, choice;

    for (i = 0; i < MAX; i++)
        head[i] = NULL;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX)
    {
        printf("Invalid number of vertices!\n");
        return 0;
    }

    printf("Enter number of edges: ");
    scanf("%d", &e);

    if (e < 0)
    {
        printf("Invalid number of edges!\n");
        return 0;
    }

    e = 0;

    printf("Enter 0 for Undirected, 1 for Directed: ");
    scanf("%d", &directed);

    if (directed != 0 && directed != 1)
    {
        printf("Invalid graph type!\n");
        return 0;
    }

    for (i = 0; i < MAX; i++)
        head[i] = NULL;

    printf("Enter edges (u v):\n");

    
    {
        int count, total;
        printf("Number of edges to enter: ");
        scanf("%d", &total);

        for (count = 0; count < total; count++)
        {
            scanf("%d%d", &u, &v);
            InsertEdge(u, v);
        }
    }

    do
    {
        printf("\n--- GRAPH ADT MENU ---\n");
        printf("1. Insert Edge\n");
        printf("2. Delete Edge\n");
        printf("3. Check Adjacent\n");
        printf("4. Check IsEmpty\n");
        printf("5. Display Matrix and Lists\n");
        printf("6. Display Degrees\n");
        printf("7. Display Memory Usage\n");
        printf("8. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter vertices: ");
                scanf("%d%d", &u, &v);
                InsertEdge(u, v);
                break;

            case 2:
                printf("Enter vertices: ");
                scanf("%d%d", &u, &v);
                DeleteEdge(u, v);
                break;

            case 3:
                printf("Enter vertices: ");
                scanf("%d%d", &u, &v);

                if (u >= 0 && u < n && v >= 0 && v < n)
                    printf("Adjacent = %s\n",
                           Adjacent(u, v) ? "Yes" : "No");
                else
                    printf("Invalid vertices!\n");

                break;

            case 4:
                if (IsEmpty())
                    printf("Graph is empty.\n");
                else
                    printf("Graph is not empty.\n");
                break;

            case 5:
                DisplayMatrix();
                DisplayList();
                break;

            case 6:
                DisplayDegree();
                break;

            case 7:
                DisplayMemory();
                break;

            case 8:
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 8);

    return 0;
}

