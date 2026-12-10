#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};


struct Node* createNode(int x) {
    struct Node *newnode;

    newnode = (struct Node*)malloc(sizeof(struct Node));

    newnode->data = x;
    newnode->left = NULL;
    newnode->right = NULL;

    return newnode;
}


struct Node* insert(struct Node *root, int x) {
    struct Node *parent = NULL;
    struct Node *temp = root;

    while (temp != NULL) {
        parent = temp;

        if (x == temp->data) {
            printf("Duplicate key not allowed!\n");
            return root;
        }

        if (x < temp->data)
            temp = temp->left;
        else
            temp = temp->right;
    }

    if (parent == NULL)
        root = createNode(x);
    else if (x < parent->data)
        parent->left = createNode(x);
    else
        parent->right = createNode(x);

    printf("Node inserted successfully.\n");

    return root;
}


struct Node* recursiveSearch(struct Node *root, int x) {
    if (root == NULL || root->data == x)
        return root;

    if (x < root->data)
        return recursiveSearch(root->left, x);
    else
        return recursiveSearch(root->right, x);
}


struct Node* iterativeSearch(struct Node *root, int x) {
    while (root != NULL) {
        if (root->data == x)
            return root;

        if (x < root->data)
            root = root->left;
        else
            root = root->right;
    }

    return NULL;
}


struct Node* findMax(struct Node *root) {
    while (root->right != NULL)
        root = root->right;

    return root;
}


struct Node* deleteNode(struct Node *root, int x) {
    struct Node *temp;
    struct Node *parent;

    if (root == NULL) {
        printf("Key not found.\n");
        return NULL;
    }

    if (x < root->data)
        root->left = deleteNode(root->left, x);

    else if (x > root->data)
        root->right = deleteNode(root->right, x);

    else {
        
        if (root->left == NULL && root->right == NULL) {
            free(root);
            printf("Deleted: Leaf node.\n");
            return NULL;
        }

        
        else if (root->left == NULL || root->right == NULL) {
            temp = root;

            if (root->left != NULL)
                root = root->left;
            else
                root = root->right;

            free(temp);
            printf("Deleted: Node with one child.\n");
        }

        
        else {
            parent = findMax(root->left);

            root->data = parent->data;

            root->left = deleteNode(root->left, parent->data);

            printf("Deleted: Node with two children using predecessor.\n");
        }
    }

    return root;
}


void inorder(struct Node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}


int minimum(struct Node *root) {
    while (root->left != NULL)
        root = root->left;

    return root->data;
}


int maximum(struct Node *root) {
    while (root->right != NULL)
        root = root->right;

    return root->data;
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


int countNodes(struct Node *root) {
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}


void display(struct Node *root, int space) {
    int i;

    if (root == NULL)
        return;

    space = space + 5;

    display(root->right, space);

    printf("\n");

    for (i = 5; i < space; i++)
        printf(" ");

    printf("%d\n", root->data);

    display(root->left, space);
}


int main() {
    struct Node *root = NULL;
    struct Node *temp;
    int choice, x;

    while (1) {
        printf("\n\n--- BST DICTIONARY ---\n");
        printf("1. Insert\n");
        printf("2. Recursive Search\n");
        printf("3. Iterative Search\n");
        printf("4. Delete\n");
        printf("5. Inorder Display\n");
        printf("6. Minimum\n");
        printf("7. Maximum\n");
        printf("8. Height\n");
        printf("9. Count Nodes\n");
        printf("10. Display Tree\n");
        printf("11. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Enter value: ");
                scanf("%d", &x);
                root = insert(root, x);
                break;

            case 2:
                printf("Enter key to search: ");
                scanf("%d", &x);

                temp = recursiveSearch(root, x);

                if (temp != NULL)
                    printf("Key found.\n");
                else
                    printf("Key not found.\n");
                break;

            case 3:
                printf("Enter key to search: ");
                scanf("%d", &x);

                temp = iterativeSearch(root, x);

                if (temp != NULL)
                    printf("Key found.\n");
                else
                    printf("Key not found.\n");
                break;

            case 4:
                printf("Enter key to delete: ");
                scanf("%d", &x);
                root = deleteNode(root, x);
                break;

            case 5:
                printf("Inorder: ");
                inorder(root);
                printf("\n");
                break;

            case 6:
                if (root == NULL)
                    printf("Tree is empty.\n");
                else
                    printf("Minimum: %d\n", minimum(root));
                break;

            case 7:
                if (root == NULL)
                    printf("Tree is empty.\n");
                else
                    printf("Maximum: %d\n", maximum(root));
                break;

            case 8:
                printf("Height: %d\n", height(root));
                break;

            case 9:
                printf("Total Nodes: %d\n", countNodes(root));
                break;

            case 10:
                if (root == NULL)
                    printf("Tree is empty.\n");
                else
                    display(root, 0);
                break;

            case 11:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}
