
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


struct Node {
    int data;
    struct Node *next;
};

struct Node *head = NULL;


void insertFront(int x) {
    struct Node *n;
    n = (struct Node*)malloc(sizeof(struct Node));
    n->data = x;
    n->next = head;
    head = n;
}


void insertEnd(int x) {
    struct Node *n, *temp;
    n = (struct Node*)malloc(sizeof(struct Node));
    n->data = x;
    n->next = NULL;

    if (head == NULL) {
        head = n;
        return;
    }

    temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = n;
}


void insertAfter(int key, int x) {
    struct Node *temp = head, *n;

    while (temp != NULL && temp->data != key)
        temp = temp->next;

    if (temp == NULL) {
        printf("Key not found\n");
        return;
    }

    n = (struct Node*)malloc(sizeof(struct Node));
    n->data = x;
    n->next = temp->next;
    temp->next = n;
}


void deleteKey(int key) {
    struct Node *temp = head, *prev = NULL;

    while (temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Key not found\n");
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);
    printf("Node deleted\n");
}


void search(int key) {
    struct Node *temp = head;

    while (temp != NULL) {
        if (temp->data == key) {
            printf("Element found\n");
            return;
        }
        temp = temp->next;
    }
    printf("Element not found\n");
}

/* Display */
void display(struct Node *h) {
    if (h == NULL) {
        printf("List is empty\n");
        return;
    }

    while (h != NULL) {
        printf("%d -> ", h->data);
        h = h->next;
    }
    printf("NULL\n");
}


void length() {
    int count = 0;
    struct Node *temp = head;

    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    printf("Length = %d\n", count);
}


void invert() {
    struct Node *lead = NULL;
    struct Node *middle = head;
    struct Node *trail = NULL;

    while (middle != NULL) {
        lead = middle->next;
        middle->next = trail;
        trail = middle;
        middle = lead;
    }
    head = trail;
    printf("List reversed\n");
}


void concatenate() {
    struct Node *temp, *n, *second = NULL;
    int x;

    printf("Enter elements of second list (enter -1 to stop):\n");

    while (1) {
        scanf("%d", &x);
        if (x == -1)
            break;

        n = (struct Node*)malloc(sizeof(struct Node));
        n->data = x;
        n->next = NULL;

        if (second == NULL)
            second = n;
        else {
            temp = second;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = n;
        }
    }

    if (head == NULL)
        head = second;
    else {
        temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = second;
    }

    printf("Lists concatenated\n");
}


void freeList(struct Node *h) {
    struct Node *temp;
    while (h != NULL) {
        temp = h;
        h = h->next;
        free(temp);
    }
}


struct CharNode {
    char data;
    struct CharNode *next;
};

int palindrome(char word[]) {
    struct CharNode *stack = NULL;
    struct CharNode *front = NULL, *rear = NULL;
    struct CharNode *n, *temp;
    int i, result = 1;
    char a, b;

    
    for (i = 0; word[i] != '\0'; i++) {
        n = (struct CharNode*)malloc(sizeof(struct CharNode));
        n->data = word[i];
        n->next = stack;
        stack = n;

        n = (struct CharNode*)malloc(sizeof(struct CharNode));
        n->data = word[i];
        n->next = NULL;

        if (front == NULL)
            front = rear = n;
        else {
            rear->next = n;
            rear = n;
        }
    }

    
    while (stack != NULL && front != NULL) {
        a = stack->data;
        b = front->data;

        if (a != b)
            result = 0;

        temp = stack;
        stack = stack->next;
        free(temp);

        temp = front;
        front = front->next;
        free(temp);
    }

    rear = NULL;
    return result;
}

int main() {
    int choice, x, key;
    char word[50];

    do {
        printf("\n1.Insert Front");
        printf("\n2.Insert End");
        printf("\n3.Insert After Key");
        printf("\n4.Delete Key");
        printf("\n5.Search");
        printf("\n6.Display");
        printf("\n7.Length");
        printf("\n8.Invert");
        printf("\n9.Concatenate");
        printf("\n10.Palindrome Check");
        printf("\n11.Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &x);
                insertFront(x);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &x);
                insertEnd(x);
                break;

            case 3:
                printf("Enter key and value: ");
                scanf("%d%d", &key, &x);
                insertAfter(key, x);
                break;

            case 4:
                printf("Enter key: ");
                scanf("%d", &key);
                deleteKey(key);
                break;

            case 5:
                printf("Enter key: ");
                scanf("%d", &key);
                search(key);
                break;

            case 6:
                display(head);
                break;

            case 7:
                length();
                break;

            case 8:
                invert();
                break;

            case 9:
                concatenate();
                break;

            case 10:
                printf("Enter a word: ");
                scanf("%49s", word);

                if (palindrome(word))
                    printf("Palindrome\n");
                else
                    printf("Not a palindrome\n");
                break;

            case 11:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice\n");
        }
    } while (choice != 11);

    freeList(head);
    return 0;
}

