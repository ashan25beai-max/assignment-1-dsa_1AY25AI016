
#include <stdio.h>
#include <stdlib.h>

struct Job
{
    int id;
    char name[30];
};

struct Job *queue;
int front = 0, rear = -1;
int count = 0, capacity = 4;

void resize()
{
    int i;
    struct Job *temp;

    temp = (struct Job *)malloc(capacity * 2 * sizeof(struct Job));

    for (i = 0; i < count; i++)
        temp[i] = queue[(front + i) % capacity];

    free(queue);

    queue = temp;
    capacity = capacity * 2;
    front = 0;
    rear = count - 1;

    printf("Queue resized. New capacity = %d\n", capacity);
}

void addJob()
{
    if (count == capacity)
        resize();

    rear = (rear + 1) % capacity;

    printf("Enter Job ID: ");
    scanf("%d", &queue[rear].id);

    printf("Enter Job Name: ");
    scanf("%29s", queue[rear].name);

    count++;

    printf("Job added successfully!\n");
}

void processJob()
{
    if (count == 0)
    {
        printf("Queue is empty!\n");
        return;
    }

    printf("Processing Job: %d %s\n",
           queue[front].id, queue[front].name);

    front = (front + 1) % capacity;
    count--;

    if (count == 0)
    {
        front = 0;
        rear = -1;
    }
}

void display()
{
    int i, index;

    if (count == 0)
    {
        printf("Queue is empty!\n");
        return;
    }

    printf("\nPrint Jobs:\n");

    for (i = 0; i < count; i++)
    {
        index = (front + i) % capacity;

        printf("ID: %d  Name: %s\n",
               queue[index].id, queue[index].name);
    }
}

void show()
{
    printf("\nFront = %d", front);
    printf("\nRear = %d", rear);
    printf("\nCapacity = %d\n", capacity);
}

int main()
{
    int choice;

    queue = (struct Job *)malloc(capacity * sizeof(struct Job));

    if (queue == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    while (1)
    {
        printf("\n--- PRINT SPOOLER ---\n");
        printf("1. Add Job\n");
        printf("2. Process Job\n");
        printf("3. Display Queue\n");
        printf("4. Show Front, Rear and Capacity\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addJob();
                break;

            case 2:
                processJob();
                break;

            case 3:
                display();
                break;

            case 4:
                show();
                break;

            case 5:
                free(queue);
                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

