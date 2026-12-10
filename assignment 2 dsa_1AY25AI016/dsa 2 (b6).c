
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *llink;
    struct Node *rlink;
};


struct Node* createHead() {
    struct Node *head;
    head = (struct Node*)malloc(sizeof(struct Node));

    head->llink = head;
    head->rlink = head;

    return head;
}


void dinsert(struct Node *node, struct Node *newnode) {
    newnode->rlink = node->rlink;
    newnode->llink = node;

    node->rlink->llink = newnode;
    node->rlink = newnode;
}


void ddelete(struct Node *head, struct Node *deleted) {
    if (deleted == head) {
        printf("Cannot delete head node\n");
        return;
    }

    if (deleted == NULL || head->rlink == head) {
        printf("List is empty\n");
        return;
    }

    deleted->llink->rlink = deleted->rlink;
    deleted->rlink->llink = deleted->llink;

    free(deleted);
    printf("Node deleted\n");
}


void displayForward(struct Node *head) {
    struct Node *temp = head->rlink;

    printf("Forward: ");

    if (temp == head) {
        printf("List is empty\n");
        return;
    }

    while (temp != head) {
        printf("%d ", temp->data);
        temp = temp->rlink;
    }

    printf("\n");
}


void displayBackward(struct Node *head) {
    struct Node *temp = head->llink;

    printf("Backward: ");

    if (temp == head) {
        printf("List is empty\n");
        return;
    }

    while (temp != head) {
        printf("%d ", temp->data);
        temp = temp->llink;
    }

    printf("\n");
}


int verify(struct Node *head) {
    struct Node *temp = head;

    do {
        if (temp != temp->llink->rlink ||
            temp != temp->rlink->llink) {
            return 0;
        }

        temp = temp->rlink;

    } while (temp != head);

    return 1;
}


struct Node* search(struct Node *head, int key) {
    struct Node *temp = head->rlink;

    while (temp != head) {
        if (temp->data == key)
            return temp;

        temp = temp->rlink;
    }

    return NULL;
}


void deleteAll(struct Node *head) {
    struct Node *temp;

    while (head->rlink != head) {
        temp = head->rlink;
        head->rlink = temp->rlink;
        temp->rlink->llink = head;
        free(temp);
    }

    head->llink = head;
}

int main() {
    struct Node *head, *n, *temp;
    int choice, x, key;

    head = createHead();

    do {
        printf("\n1.Insert at End");
        printf("\n2.Insert After Key");
        printf("\n3.Delete by Key");
        printf("\n4.Display Forward");
        printf("\n5.Display Backward");
        printf("\n6.Verify");
        printf("\n7.Delete All");
        printf("\n8.Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &x);

                n = (struct Node*)malloc(sizeof(struct Node));
                n->data = x;

                dinsert(head->llink, n);
                printf("Inserted\n");
                break;

            case 2:
                printf("Enter key and value: ");
                scanf("%d%d", &key, &x);

                temp = search(head, key);

                if (temp == NULL) {
                    printf("Key not found\n");
                } else {
                    n = (struct Node*)malloc(sizeof(struct Node));
                    n->data = x;

                    dinsert(temp, n);
                    printf("Inserted\n");
                }
                break;

            case 3:
                printf("Enter value to delete: ");
                scanf("%d", &key);

                temp = search(head, key);

                if (temp == NULL)
                    printf("Node not found\n");
                else
                    ddelete(head, temp);
                break;

            case 4:
                displayForward(head);
                break;

            case 5:
                displayBackward(head);
                break;

            case 6:
                if (verify(head))
                    printf("List is valid\n");
                else
                    printf("List is invalid\n");
                break;

            case 7:
                deleteAll(head);
                printf("All nodes deleted\n");
                break;

            case 8:
                deleteAll(head);
                free(head);
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while (choice != 8);

    return 0;
}

