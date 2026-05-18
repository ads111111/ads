#include <stdio.h>
#include <stdlib.h>

#define MAX 2
#define MIN 1

typedef struct BTreeNode {
    int key[MAX + 1];
    struct BTreeNode *child[MAX + 2];
    int count;
} BTreeNode;

BTreeNode *root = NULL;

BTreeNode* createNode(int key, BTreeNode *child) {
    BTreeNode *newNode;
    newNode = (BTreeNode*)malloc(sizeof(BTreeNode));

    newNode->key[1] = key;
    newNode->count = 1;
    newNode->child[0] = root;
    newNode->child[1] = child;

    return newNode;
}

void insertNode(int key, int pos, BTreeNode *node, BTreeNode *child) {
    int j = node->count;

    while (j > pos) {
        node->key[j + 1] = node->key[j];
        node->child[j + 1] = node->child[j];
        j--;
    }

    node->key[j + 1] = key;
    node->child[j + 1] = child;
    node->count++;
}

void splitNode(int key, int *pkey, int pos, BTreeNode *node,
               BTreeNode *child, BTreeNode **newNode) {

    int median, j;

    if (pos > MIN)
        median = MIN + 1;
    else
        median = MIN;

    *newNode = (BTreeNode*)malloc(sizeof(BTreeNode));
    j = median + 1;

    while (j <= MAX) {
        (*newNode)->key[j - median] = node->key[j];
        (*newNode)->child[j - median] = node->child[j];
        j++;
    }

    node->count = median;
    (*newNode)->count = MAX - median;

    if (pos <= MIN)
        insertNode(key, pos, node, child);
    else
        insertNode(key, pos - median, *newNode, child);

    *pkey = node->key[node->count];
    (*newNode)->child[0] = node->child[node->count];
    node->count--;
}

int setValue(int key, int *pkey,
             BTreeNode *node, BTreeNode **child) {

    int pos;

    if (!node) {
        *pkey = key;
        *child = NULL;
        return 1;
    }

    if (key < node->key[1])
        pos = 0;
    else {
        for (pos = node->count;
             (key < node->key[pos] && pos > 1); pos--);

        if (key == node->key[pos]) {
            printf("Duplicates not allowed\n");
            return 0;
        }
    }

    if (setValue(key, pkey, node->child[pos], child)) {

        if (node->count < MAX)
            insertNode(*pkey, pos, node, *child);
        else {
            splitNode(*pkey, pkey, pos, node, *child, child);
            return 1;
        }
    }
    return 0;
}

void insert(int key) {

    int flag, i;
    BTreeNode *child;

    flag = setValue(key, &i, root, &child);

    if (flag)
        root = createNode(i, child);
}

void traverse(BTreeNode *node) {

    int i;

    if (node) {
        for (i = 0; i < node->count; i++) {
            traverse(node->child[i]);
            printf("%d ", node->key[i + 1]);
        }
        traverse(node->child[i]);
    }
}

int main() {

    int n,x;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++) {
        printf("Enter element: ");
        scanf("%d", &x);
        insert(x);
    }

    printf("B-Tree traversal:\n");
    traverse(root);

    return 0;
}