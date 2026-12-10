#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000

struct Node {
    char data;
    struct Node *left, *right;
};

struct Node *arr[MAX];
int pos = 0;

struct Node* createNode(char ch) {
    struct Node *newnode;

    newnode = (struct Node*)malloc(sizeof(struct Node));
    newnode->data = ch;
    newnode->left = NULL;
    newnode->right = NULL;

    return newnode;
}

int search(char in[], char ch, int start, int end) {
    int i;

    for (i = start; i <= end; i++) {
        if (in[i] == ch)
            return i;
    }

    return -1;
}


struct Node* buildTree(char pre[], char in[], int start, int end) {
    struct Node *root;
    int index;

    if (start > end)
        return NULL;

    index = search(in, pre[pos], start, end);

    if (index == -1)
        return NULL;

    root = createNode(pre[pos]);
    pos++;

    root->left = buildTree(pre, in, start, index - 1);
    root->right = buildTree(pre, in, index + 1, end);

    return root;
}


void convert(struct Node *root, int i) {
    if (root == NULL || i >= MAX)
        return;

    arr[i] = root;

    convert(root->left, 2 * i);
    convert(root->right, 2 * i + 1);
}


int maxIndex() {
    int i;

    for (i = MAX - 1; i >= 1; i--) {
        if (arr[i] != NULL)
            return i;
    }

    return 0;
}

int main() {
    char pre[100], in[100];
    int n, i, max, wasted, index;
    int j;
    struct Node *temp;

    printf("Enter preorder: ");
    scanf("%99s", pre);

    printf("Enter inorder: ");
    scanf("%99s", in);

    n = strlen(pre);

    if (n != strlen(in)) {
        printf("Error: Different sequence lengths");
        return 0;
    }

    
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (pre[i] == pre[j] || in[i] == in[j]) {
                printf("Error: Duplicate characters found");
                return 0;
            }
        }

        if (search(in, pre[i], 0, n - 1) == -1) {
            printf("Error: Inconsistent input");
            return 0;
        }
    }

    pos = 0;
    temp = buildTree(pre, in, 0, n - 1);

    if (pos != n) {
        printf("Error: Invalid traversal sequences");
        return 0;
    }

    
    for (i = 0; i < MAX; i++)
        arr[i] = NULL;

    convert(temp, 1);

    max = maxIndex();

    printf("\nArray Representation:\n");

    for (i = 1; i <= max; i++) {
        if (arr[i] != NULL)
            printf("%d : %c\n", i, arr[i]->data);
        else
            printf("%d : Blank\n", i);
    }

    wasted = max - n;

    printf("\nTotal Nodes: %d", n);
    printf("\nWasted Cells: %d", wasted);

    printf("\nEnter index: ");
    scanf("%d", &index);

    if (index < 1 || index >= MAX || arr[index] == NULL) {
        printf("No node exists at this index");
        return 0;
    }

    temp = arr[index];

    printf("\nCurrent Node: %c", temp->data);

    printf("\nParent: ");
    if (index == 1)
        printf("No Parent");
    else if (arr[index / 2] != NULL)
        printf("%c", arr[index / 2]->data);
    else
        printf("Blank");

    printf("\nLeft Child: ");
    if (2 * index < MAX && arr[2 * index] != NULL)
        printf("%c", arr[2 * index]->data);
    else
        printf("Blank");

    printf("\nRight Child: ");
    if (2 * index + 1 < MAX && arr[2 * index + 1] != NULL)
        printf("%c", arr[2 * index + 1]->data);
    else
        printf("Blank");

    
    printf("\n\nPointer Comparison:");

    if (index == 1 || arr[index / 2] == temp->left ||
        arr[index / 2] == temp->right)
        printf("\nParent: Matched");
    else
        printf("\nParent: Not Matched");

    if (2 * index < MAX && arr[2 * index] == temp->left)
        printf("\nLeft Child: Matched");
    else
        printf("\nLeft Child: Not Matched");

    if (2 * index + 1 < MAX && arr[2 * index + 1] == temp->right)
        printf("\nRight Child: Matched");
    else
        printf("\nRight Child: Not Matched");

    return 0;
}
