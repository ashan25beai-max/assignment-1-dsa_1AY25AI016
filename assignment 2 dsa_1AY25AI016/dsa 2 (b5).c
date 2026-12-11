
#include <stdio.h>
#include <stdlib.h>

#define HEAD 0
#define ENTRY 1

typedef struct matrix_node *matrix_pointer;

typedef struct {
    int row;
    int col;
    int value;
} entry;

typedef struct matrix_node {
    matrix_pointer down;
    matrix_pointer right;
    int tag;

    union {
        matrix_pointer next;
        entry data;
    } u;
} matrix_node;

int main() {
    matrix_pointer *hdnode;
    matrix_pointer master, temp, newnode;
    matrix_pointer *row_tail, *col_tail;
    int rows, cols, terms;
    int i, j, r, c, v;
    int count = 0, sum;
    int max;

    printf("Enter rows, columns and terms: ");
    scanf("%d%d%d", &rows, &cols, &terms);

    max = (rows > cols) ? rows : cols;

    
    hdnode = (matrix_pointer*)malloc(max * sizeof(matrix_pointer));
    row_tail = (matrix_pointer*)malloc(rows * sizeof(matrix_pointer));
    col_tail = (matrix_pointer*)malloc(cols * sizeof(matrix_pointer));

    
    master = (matrix_pointer)malloc(sizeof(matrix_node));
    master->tag = HEAD;
    master->u.next = master;
    master->right = master;
    master->down = master;
    count++;

    
    for (i = 0; i < max; i++) {
        hdnode[i] = (matrix_pointer)malloc(sizeof(matrix_node));
        hdnode[i]->tag = HEAD;
        hdnode[i]->u.next = master;
        hdnode[i]->right = hdnode[i];
        hdnode[i]->down = hdnode[i];
        count++;
    }

   
    master->u.next = hdnode[0];

    for (i = 0; i < max - 1; i++)
        hdnode[i]->u.next = hdnode[i + 1];

    hdnode[max - 1]->u.next = master;

   
    for (i = 0; i < rows; i++)
        row_tail[i] = hdnode[i];

    for (i = 0; i < cols; i++)
        col_tail[i] = hdnode[i];

   
    printf("Enter row, column and value of each term:\n");

    for (i = 0; i < terms; i++) {
        scanf("%d%d%d", &r, &c, &v);

        if (r < 0 || r >= rows || c < 0 || c >= cols || v == 0) {
            printf("Invalid term\n");
            return 1;
        }

        newnode = (matrix_pointer)malloc(sizeof(matrix_node));
        newnode->tag = ENTRY;
        newnode->u.data.row = r;
        newnode->u.data.col = c;
        newnode->u.data.value = v;

        
        newnode->right = hdnode[r];
        row_tail[r]->right = newnode;
        row_tail[r] = newnode;

        
        newnode->down = hdnode[c];
        col_tail[c]->down = newnode;
        col_tail[c] = newnode;

        count++;
    }

   
    printf("\nSparse Matrix:\n");

    for (i = 0; i < rows; i++) {
        temp = hdnode[i]->right;

        for (j = 0; j < cols; j++) {
            if (temp != hdnode[i] && temp->u.data.col == j) {
                printf("%5d", temp->u.data.value);
                temp = temp->right;
            } else {
                printf("%5d", 0);
            }
        }
        printf("\n");
    }

    
    printf("\nAllocated nodes = %d\n", count);
    printf("Expected nodes = %d\n", max + terms + 1);

    if (count == max + terms + 1)
        printf("Node count is correct\n");
    else
        printf("Node count is incorrect\n");

    
    printf("\nColumn sums:\n");

    for (i = 0; i < cols; i++) {
        sum = 0;
        temp = hdnode[i]->down;

        while (temp != hdnode[i]) {
            sum = sum + temp->u.data.value;
            temp = temp->down;
        }

        printf("Column %d = %d\n", i, sum);
    }

   
    for (i = 0; i < rows; i++) {
        temp = hdnode[i]->right;

        while (temp != hdnode[i]) {
            newnode = temp;
            temp = temp->right;
            free(newnode);
        }
    }

   
    for (i = 0; i < max; i++)
        free(hdnode[i]);

    free(master);
    free(hdnode);
    free(row_tail);
    free(col_tail);

    return 0;
}

