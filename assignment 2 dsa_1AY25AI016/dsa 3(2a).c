#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char data;
    struct Node *left, *right;
};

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


void postorder(struct Node *root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%c ", root->data);
    }
}


void preorder(struct Node *root) {
    if (root != NULL) {
        printf("%c", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}


void inorder(struct Node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%c", root->data);
        inorder(root->right);
    }
}

int main() {
    char pre[100], in[100];
    char p[100], q[100];
    int n, i, j;
    struct Node *root;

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
    }

    
    for (i = 0; i < n; i++) {
        if (search(in, pre[i], 0, n - 1) == -1) {
            printf("Error: Inconsistent input");
            return 0;
        }
    }

    pos = 0;
    root = buildTree(pre, in, 0, n - 1);

    if (pos != n) {
        printf("Error: Invalid traversal sequences");
        return 0;
    }

    printf("\nPostorder: ");
    postorder(root);

    preorder(root);
    strcpy(p, "");
    strcpy(q, "");

    
    i = 0;
    {
        struct Node *stack[100];
        struct Node *temp = root;
        int top = -1;

        while (temp != NULL || top != -1) {
            while (temp != NULL) {
                p[i++] = temp->data;
                stack[++top] = temp;
                temp = temp->left;
            }

            temp = stack[top--];
            temp = temp->right;
        }
    }
    p[i] = '\0';

    i = 0;
    {
        struct Node *stack[100];
        struct Node *temp = root;
        int top = -1;

        while (temp != NULL || top != -1) {
            while (temp != NULL) {
                stack[++top] = temp;
                temp = temp->left;
            }

            temp = stack[top--];
            q[i++] = temp->data;
            temp = temp->right;
        }
    }
    q[i] = '\0';

    printf("\nGenerated Preorder: %s", p);
    printf("\nGenerated Inorder: %s", q);

    if (strcmp(pre, p) == 0 && strcmp(in, q) == 0)
        printf("\nVerification: Successful");
    else
        printf("\nVerification: Failed");

    return 0;
}
