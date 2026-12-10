
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    char data;
    struct Node *left_child;
    struct Node *right_child;
    int left_thread;
    int right_thread;
};

typedef struct Node Node;

Node *head;
int nullCount = 0;

Node *createNode(char data)
{
    Node *newNode;

    newNode = (Node *)malloc(sizeof(Node));

    newNode->data = data;
    newNode->left_child = NULL;
    newNode->right_child = NULL;
    newNode->left_thread = 0;
    newNode->right_thread = 0;

    return newNode;
}


void countNull(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    if (root->left_child == NULL)
        nullCount++;

    if (root->right_child == NULL)
        nullCount++;

    countNull(root->left_child);
    countNull(root->right_child);
}


void createThreads(Node *root, Node **prev)
{
    if (root == NULL)
        return;

    createThreads(root->left_child, prev);

    if (root->left_child == NULL)
    {
        root->left_thread = 1;
        root->left_child = *prev;
    }

    if (*prev != head && (*prev)->right_child == NULL)
    {
        (*prev)->right_thread = 1;
        (*prev)->right_child = root;
    }

    *prev = root;

    createThreads(root->right_child, prev);
}


Node *insucc(Node *ptr)
{
    Node *temp;

    if (ptr->right_thread == 1)
        return ptr->right_child;

    temp = ptr->right_child;

    while (temp->left_thread == 0)
        temp = temp->left_child;

    return temp;
}


void tinorder()
{
    Node *ptr;

    ptr = head->left_child;

    while (ptr->left_thread == 0)
        ptr = ptr->left_child;

    while (ptr != head)
    {
        printf("%c ", ptr->data);
        ptr = insucc(ptr);
    }
}


void displayLinks()
{
    Node *ptr;
    int threads = 0;

    ptr = head->left_child;

    while (ptr->left_thread == 0)
        ptr = ptr->left_child;

    while (ptr != head)
    {
        printf("\nNode %c:\n", ptr->data);

        if (ptr->left_thread == 1)
        {
            if (ptr->left_child == head)
                printf("Left Thread  -> HEAD\n");
            else
                printf("Left Thread  -> %c\n",
                       ptr->left_child->data);

            threads++;
        }
        else
        {
            printf("Left Child   -> %c\n",
                   ptr->left_child->data);
        }

        if (ptr->right_thread == 1)
        {
            if (ptr->right_child == head)
                printf("Right Thread -> HEAD\n");
            else
                printf("Right Thread -> %c\n",
                       ptr->right_child->data);

            threads++;
        }
        else
        {
            printf("Right Child  -> %c\n",
                   ptr->right_child->data);
        }

        ptr = insucc(ptr);
    }

    printf("\nTotal threads = %d\n", threads);
}


void insert_right(Node *parent, Node *child)
{
    Node *temp;

    if (parent->right_thread == 1)
    {
        child->right_child = parent->right_child;
        child->right_thread = 1;

        child->left_child = parent;
        child->left_thread = 1;
    }
    else
    {
        temp = parent->right_child;

        child->right_child = temp;
        child->right_thread = 0;

        child->left_child = parent;
        child->left_thread = 1;

        
        while (temp->left_thread == 0)
            temp = temp->left_child;

        temp->left_child = child;
    }

    parent->right_child = child;
    parent->right_thread = 0;
}

int main()
{
    Node *root, *prev;

    

    root = createNode('A');

    root->left_child = createNode('B');
    root->right_child = createNode('C');

    root->left_child->left_child = createNode('D');
    root->left_child->right_child = createNode('E');

    root->left_child->right_child->left_child =
        createNode('H');

    root->right_child->left_child = createNode('F');
    root->right_child->right_child = createNode('G');

    root->right_child->right_child->left_child =
        createNode('I');

    
    countNull(root);

    printf("NULL links before threading = %d\n",
           nullCount);

    
    head = createNode('X');

    head->left_child = root;
    head->left_thread = 0;

    head->right_child = head;
    head->right_thread = 1;

    
    prev = head;
    createThreads(root, &prev);

    
    prev->right_child = head;
    prev->right_thread = 1;

    printf("\nInorder Traversal:\n");
    tinorder();

    printf("\n\nThreaded Tree Links:\n");
    displayLinks();

    printf("\nNULL links before threading = %d\n",
           nullCount);

    printf("Threads after threading = 10\n");

    return 0;
}

