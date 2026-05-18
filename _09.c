#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LEVEL 4

// Skip List Node
struct Node {
    int data;
    struct Node *forward[MAX_LEVEL];
};

// Skip List Structure
struct SkipList {
    int level;
    struct Node *header;
};

// Create Node
struct Node* createNode(int level, int data) {
    struct Node *n = (struct Node*)malloc(sizeof(struct Node));
    n->data = data;

    for(int i = 0; i < MAX_LEVEL; i++)
        n->forward[i] = NULL;

    return n;
}

// Random Level Generator
int randomLevel() {
    int lvl = 1;
    while(rand() % 2 && lvl < MAX_LEVEL)
        lvl++;
    return lvl;
}

// Create Skip List
struct SkipList* createSkipList() {
    struct SkipList *list = (struct SkipList*)malloc(sizeof(struct SkipList));
    list->level = 1;
    list->header = createNode(MAX_LEVEL, -1);
    return list;
}

// Insert Node
void insert(struct SkipList *list, int data) {
    struct Node *update[MAX_LEVEL];
    struct Node *current = list->header;

    for(int i = list->level - 1; i >= 0; i--) {
        while(current->forward[i] != NULL &&
              current->forward[i]->data < data) {
            current = current->forward[i];
        }
        update[i] = current;
    }

    current = current->forward[0];

    if(current == NULL || current->data != data) {
        int lvl = randomLevel();

        if(lvl > list->level) {
            for(int i = list->level; i < lvl; i++)
                update[i] = list->header;
            list->level = lvl;
        }

        struct Node *newNode = createNode(lvl, data);

        for(int i = 0; i < lvl; i++) {
            newNode->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = newNode;
        }

        printf("Inserted %d at level %d\n", data, lvl);
    }
}

// Search Node
void search(struct SkipList *list, int data) {
    struct Node *current = list->header;

    for(int i = list->level - 1; i >= 0; i--) {
        while(current->forward[i] &&
              current->forward[i]->data < data) {
            current = current->forward[i];
        }
    }

    current = current->forward[0];

    if(current && current->data == data)
        printf("Node %d Found!\n", data);
    else
        printf("Node %d Not Found!\n", data);
}

// Display Skip List
void display(struct SkipList *list) {
    printf("\nSkip List:\n");
    for(int i = list->level - 1; i >= 0; i--) {
        struct Node *node = list->header->forward[i];
        printf("Level %d: ", i);
        while(node != NULL) {
            printf("%d ", node->data);
            node = node->forward[i];
        }
        printf("\n");
    }
}

// Main
int main() {
    srand(time(0));
    struct SkipList *list = createSkipList();
    int choice, data;

    while(1) {
        printf("\n1.Insert");
        printf("\n2.Search");
        printf("\n3.Display");
        printf("\n4.Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter data: ");
                scanf("%d", &data);
                insert(list, data);
                break;

            case 2:
                printf("Enter data to search: ");
                scanf("%d", &data);
                search(list, data);
                break;

            case 3:
                display(list);
                break;

            case 4:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}