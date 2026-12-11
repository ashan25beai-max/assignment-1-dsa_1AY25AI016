
#include <stdio.h>

#define MEMORY_SIZE 12

int memory[MEMORY_SIZE];
int top[10], boundary[10];
int n;

void display()
{
    int i;

    printf("\nTop: ");
    for (i = 0; i < n; i++)
        printf("%d ", top[i]);

    printf("\nBoundary: ");
    for (i = 0; i < n; i++)
        printf("%d ", boundary[i]);

    printf("\nMemory: ");
    for (i = 0; i < MEMORY_SIZE; i++)
    {
        if (memory[i] == -1)
            printf("- ");
        else
            printf("%d ", memory[i]);
    }

    printf("\n");
}

int stack_full(int s)
{
    int i, j, k;

    /* Look for free space on right */
    for (i = s + 1; i < n; i++)
    {
        if (top[i] < boundary[i])
        {
            for (j = i; j > s; j--)
            {
                for (k = top[j - 1] + 1; k <= top[j]; k++)
                    memory[k - 1] = memory[k];

                top[j]++;
            }

            boundary[s]++;
            return 1;
        }
    }

    /* Look for free space on left */
    for (i = s - 1; i >= 0; i--)
    {
        if (top[i] < boundary[i])
        {
            for (j = i; j < s; j++)
            {
                top[j]--;
                boundary[j]--;
            }

            return 1;
        }
    }

    return 0;
}

void add(int s, int item)
{
    if (top[s] == boundary[s])
    {
        if (!stack_full(s))
        {
            printf("Memory full!\n");
            return;
        }
    }

    memory[++top[s]] = item;

    printf("\nPushed %d into Stack %d\n", item, s);
    display();
}

void delete(int s)
{
    if (top[s] == (s == 0 ? -1 : boundary[s - 1]))
    {
        printf("Stack %d is empty!\n", s);
        return;
    }

    printf("\nDeleted %d from Stack %d\n",
           memory[top[s]], s);

    memory[top[s]--] = -1;

    display();
}

int main()
{
    int i, choice, s, item;

    printf("Enter number of stacks: ");
    scanf("%d", &n);

    if (n < 1 || n > 10)
    {
        printf("Invalid number of stacks!\n");
        return 0;
    }

    for (i = 0; i < MEMORY_SIZE; i++)
        memory[i] = -1;

    for (i = 0; i < n; i++)
    {
        top[i] = (MEMORY_SIZE / n) * i - 1;
        boundary[i] = (MEMORY_SIZE / n) * (i + 1) - 1;
    }

    display();

    while (1)
    {
        printf("\n1. Push\n2. Pop\n3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            printf("Enter stack number (0 to %d): ", n - 1);
            scanf("%d", &s);

            if (s < 0 || s >= n)
            {
                printf("Invalid stack number!\n");
                continue;
            }

            printf("Enter item: ");
            scanf("%d", &item);

            add(s, item);
        }
        else if (choice == 2)
        {
            printf("Enter stack number: ");
            scanf("%d", &s);

            if (s < 0 || s >= n)
            {
                printf("Invalid stack number!\n");
                continue;
            }

            delete(s);
        }
        else if (choice == 3)
            break;
        else
            printf("Invalid choice!\n");
    }

    return 0;
}
