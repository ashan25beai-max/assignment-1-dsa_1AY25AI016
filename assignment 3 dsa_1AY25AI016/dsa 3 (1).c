#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char data;
    struct Node *left, *right;
};

struct Node *q[100];
int front = 0, rear = 0;


struct Node* createNode(char ch) {
    struct Node *newnode;
    newnode = (struct Node*)malloc(sizeof(struct Node));

    newnode->data = ch;
    newnode->left = NULL;
    newnode->right = NULL;

    return newnode;
}


void enqueue(struct Node *p) {
    q[rear++] = p;
}

struct Node* dequeue() {
    return q[front++];
}


struct Node* buildTree() {
    struct Node *root, *temp;
    char ch[10];

    printf("Enter level order elements:\n");
    scanf("%9s", ch);

    if (strcmp(ch, "#") == 0)
        return NULL;

    root = createNode(ch[0]);

    front = 0;
    rear = 0;

    enqueue(root);

    while (front < rear) {
        temp = dequeue();

        scanf("%9s", ch);

        if (strcmp(ch, "#") != 0) {
            temp->left = createNode(ch[0]);
            enqueue(temp->left);
        }

        scanf("%9s", ch);

        if (strcmp(ch, "#") != 0) {
            temp->right = createNode(ch[0]);
            enqueue(temp->right);
        }
    }

    return root;
}


void preorder(struct Node *root) {
    if (root != NULL) {
        printf("%c ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

// Inorder traversal
void inorder(struct Node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%c ", root->data);
        inorder(root->right);
    }
}


void postorder(struct Node *root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%c ", root->data);
    }
}

// Iterative inorder using stack
void iterativeInorder(struct Node *root) {
    struct Node *stack[100];
    struct Node *temp;
    int top;

    top = -1;
    temp = root;

    while (temp != NULL || top != -1) {
        while (temp != NULL) {
            stack[++top] = temp;
            temp = temp->left;
        }

        temp = stack[top--];

        printf("%c ", temp->data);

        temp = temp->right;
    }
}


void levelOrder(struct Node *root) {
    struct Node *temp;

    if (root == NULL)
        return;

    front = 0;
    rear = 0;

    enqueue(root);

    while (front < rear) {
        temp = dequeue();

        printf("%c ", temp->data);

        if (temp->left != NULL)
            enqueue(temp->left);

        if (temp->right != NULL)
            enqueue(temp->right);
    }
}


int countNodes(struct Node *root) {
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}


int countLeaves(struct Node *root) {
    if (root == NULL)
        return 0;

    if (root->left == NULL && root->right == NULL)
        return 1;

    return countLeaves(root->left)
         + countLeaves(root->right);
}


int countDegree2(struct Node *root) {
    int count;

    if (root == NULL)
        return 0;

    count = 0;

    if (root->left != NULL && root->right != NULL)
        count = 1;

    return count + countDegree2(root->left)
                 + countDegree2(root->right);
}


int height(struct Node *root) {
    int l, r;

    if (root == NULL)
        return 0;

    l = height(root->left);
    r = height(root->right);

    if (l > r)
        return l + 1;
    else
        return r + 1;
}


int isFull(struct Node *root) {
    if (root == NULL)
        return 1;

    if (root->left == NULL && root->right == NULL)
        return 1;

    if (root->left != NULL && root->right != NULL)
        return isFull(root->left) &&
               isFull(root->right);

    return 0;
}


int main() {
    struct Node *root;
    int n, leaves, degree2, h, max, i;

    root = buildTree();

    printf("\nPreorder: ");
    preorder(root);

    printf("\nInorder: ");
    inorder(root);

    printf("\nPostorder: ");
    postorder(root);

    printf("\nIterative Inorder: ");
    iterativeInorder(root);

    printf("\nLevel Order: ");
    levelOrder(root);

    n = countNodes(root);
    leaves = countLeaves(root);
    degree2 = countDegree2(root);
    h = height(root);

    printf("\n\nTotal Nodes: %d", n);
    printf("\nLeaf Nodes (n0): %d", leaves);
    printf("\nDegree 2 Nodes (n2): %d", degree2);
    printf("\nHeight: %d", h);

    if (n == 0)
        printf("\nCheck n0 = n2 + 1: Not applicable");
    else if (leaves == degree2 + 1)
        printf("\nCheck n0 = n2 + 1: Satisfied");
    else
        printf("\nCheck n0 = n2 + 1: Not satisfied");

    max = 1;

    for (i = 0; i < h; i++)
        max = max * 2;

    max = max - 1;

    printf("\nMaximum possible nodes: %d", max);

    if (isFull(root))
        printf("\nFull Binary Tree: Yes");
    else
        printf("\nFull Binary Tree: No");

    return 0;
}
