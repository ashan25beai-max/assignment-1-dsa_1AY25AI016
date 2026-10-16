```c
#include <stdio.h>
#include <stdlib.h>

struct Student
{
    int roll_no;
    char name[20];
    float marks;
};

int main()
{
    struct Student *ptr, *temp;
    int n, i, total;
    float sum = 0, average;
    char choice;

    printf("Enter number of students: ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("Invalid number of students.\n");
        return 1;
    }

    // Dynamically allocate memory
    ptr = (struct Student *)malloc(n * sizeof(struct Student));

    if (ptr == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    total = n;

    // Read student records
    for (i = 0; i < n; i++)
    {
        printf("\nEnter roll, name, marks: ");
        scanf("%d %19s %f",
              &(ptr + i)->roll_no,
              (ptr + i)->name,
              &(ptr + i)->marks);
    }

    // Calculate average and find topper
    sum = 0;
    int topper = 0;

    for (i = 0; i < total; i++)
    {
        sum += (ptr + i)->marks;

        if ((ptr + i)->marks > (ptr + topper)->marks)
        {
            topper = i;
        }
    }

    average = sum / total;

    printf("\nAverage marks: %.2f\n", average);

    printf("Topper: %s (Roll %d, Marks %.2f)\n",
           (ptr + topper)->name,
           (ptr + topper)->roll_no,
           (ptr + topper)->marks);

    // Ask whether to add more students
    printf("\nAdd 2 more students? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y')
    {
        // Increase allocated memory using realloc
        temp = (struct Student *)realloc(
            ptr, (total + 2) * sizeof(struct Student));

        if (temp == NULL)
        {
            printf("Memory reallocation failed.\n");
            free(ptr);
            return 1;
        }

        ptr = temp;

        // Read two additional student records
        for (i = total; i < total + 2; i++)
        {
            printf("\nEnter roll, name, marks: ");
            scanf("%d %19s %f",
                  &(ptr + i)->roll_no,
                  (ptr + i)->name,
                  &(ptr + i)->marks);
        }

        total = total + 2;

        // Calculate updated average and find topper
        sum = 0;
        topper = 0;

        for (i = 0; i < total; i++)
        {
            sum += (ptr + i)->marks;

            if ((ptr + i)->marks > (ptr + topper)->marks)
            {
                topper = i;
            }
        }

        average = sum / total;

        printf("\nUpdated average marks: %.2f\n", average);

        printf("Topper: %s (Roll %d, Marks %.2f)\n",
               (ptr + topper)->name,
               (ptr + topper)->roll_no,
               (ptr + topper)->marks);
    }

    // Release allocated memory
    free(ptr);

    return 0;
}
```

