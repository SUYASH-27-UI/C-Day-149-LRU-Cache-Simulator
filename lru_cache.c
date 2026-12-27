
#include <stdio.h>
#include <stdlib.h>

#define CAPACITY 5

typedef struct Node {
    int key;
    int value;
    struct Node *previous;
    struct Node *next;
} Node;

Node *head = NULL;
Node *tail = NULL;
int cacheSize = 0;


Node *findNode(int key) {
    Node *current = head;

    while (current != NULL) {
        if (current->key == key) {
            return current;
        }

        current = current->next;
    }

    return NULL;
}


void removeNode(Node *node) {
    if (node->previous != NULL) {
        node->previous->next = node->next;
    } else {
        head = node->next;
    }

    if (node->next != NULL) {
        node->next->previous = node->previous;
    } else {
        tail = node->previous;
    }
}


void moveToFront(Node *node) {
    if (node == head) {
        return;
    }

    removeNode(node);

    node->previous = NULL;
    node->next = head;

    if (head != NULL) {
        head->previous = node;
    }

    head = node;

    if (tail == NULL) {
        tail = node;
    }
}


void put(int key, int value) {
    Node *node = findNode(key);

    if (node != NULL) {
        node->value = value;
        moveToFront(node);

        printf("Cache updated: %d = %d\n", key, value);
        return;
    }

    if (cacheSize == CAPACITY) {
        Node *oldest = tail;

        printf("LRU item removed: %d\n", oldest->key);

        removeNode(oldest);
        free(oldest);

        cacheSize--;
    }

    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->key = key;
    newNode->value = value;
    newNode->previous = NULL;
    newNode->next = head;

    if (head != NULL) {
        head->previous = newNode;
    }

    head = newNode;

    if (tail == NULL) {
        tail = newNode;
    }

    cacheSize++;

    printf("Inserted: %d = %d\n", key, value);
}


void get(int key) {
    Node *node = findNode(key);

    if (node == NULL) {
        printf("Cache MISS for key %d\n", key);
        return;
    }

    moveToFront(node);

    printf("Cache HIT: Key = %d, Value = %d\n",
           node->key, node->value);
}


void displayCache() {
    Node *current = head;

    printf("\n===== LRU CACHE =====\n");
    printf("Most Recent -> ");

    if (current == NULL) {
        printf("Cache is empty");
    }

    while (current != NULL) {
        printf("[%d:%d] ", current->key, current->value);
        current = current->next;
    }

    printf("<- Least Recent\n");
}


void freeCache() {
    Node *current = head;

    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }

    head = NULL;
    tail = NULL;
    cacheSize = 0;
}


int main() {
    int choice, key, value;

    while (1) {
        printf("\n===== LRU CACHE SIMULATOR =====\n");
        printf("1. Insert / Update\n");
        printf("2. Get Value\n");
        printf("3. Display Cache\n");
        printf("4. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            break;
        }

        if (choice == 1) {
            printf("Enter key: ");
            if (scanf("%d", &key) != 1) {
                printf("Invalid key!\n");
                break;
            }

            printf("Enter value: ");
            if (scanf("%d", &value) != 1) {
                printf("Invalid value!\n");
                break;
            }

            put(key, value);
        }
        else if (choice == 2) {
            printf("Enter key: ");
            if (scanf("%d", &key) != 1) {
                printf("Invalid key!\n");
                break;
            }

            get(key);
        }
        else if (choice == 3) {
            displayCache();
        }
        else if (choice == 4) {
            printf("Exiting cache simulator...\n");
            break;
        }
        else {
            printf("Invalid choice!\n");
        }
    }

    freeCache();
    return 0;
}
