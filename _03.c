/*
    Binary Threaded Binary Search Tree (TBST)
    Inorder Traversal without Recursion and without Stack
*/

#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
    int lbit, rbit;   // 0 = thread, 1 = child
};

struct node *head = NULL, *root = NULL;

void insert(int n) {
    struct node *temp, *parent;
    struct node *nptr;

    if (head == NULL) {
        head = (struct node *)malloc(sizeof(struct node));
        head->left = head;
        head->right = head;
        head->lbit = 0;
        head->rbit = 1;
    }

    // First node
    if (root == NULL) {
        root = (struct node *)malloc(sizeof(struct node));
        root->data = n;
        root->left = head;
        root->right = head;
        root->lbit = 0;
        root->rbit = 0;

        head->left = root;
        head->lbit = 1;
        return;
    }

    temp = root;

    while (1) {
        parent = temp;

        if (n < temp->data) {
            if (temp->lbit == 1)
                temp = temp->left;
            else
                break;
        }
        else if (n > temp->data) {
            if (temp->rbit == 1)
                temp = temp->right;
            else
                break;
        }
        else {
            printf("Duplicate not allowed!\n");
            return;
        }
    }

    nptr = (struct node *)malloc(sizeof(struct node));
    nptr->data = n;
    nptr->lbit = 0;
    nptr->rbit = 0;

    if (n < parent->data) {
        nptr->left = parent->left;
        nptr->right = parent;

        parent->left = nptr;
        parent->lbit = 1;
    }
    else {
        nptr->right = parent->right;
        nptr->left = parent;

        parent->right = nptr;
        parent->rbit = 1;
    }
}

struct node* in_successor(struct node* p) {
    if (p->rbit == 0)
        return p->right;

    p = p->right;
    while (p->lbit == 1)
        p = p->left;

    return p;
}

void inorder() {
    struct node *temp = root;

    while (temp->lbit == 1)
        temp = temp->left;

    while (temp != head) {
        printf("%d ", temp->data);
        temp = in_successor(temp);
    }
    printf("\n");
}

int main() {
    int num_nodes, n;

    printf("Enter number of nodes: ");
    scanf("%d", &num_nodes);

    for (int i = 0; i < num_nodes; i++) {
        printf("Enter data: ");
        scanf("%d", &n);
        insert(n);
    }

    printf("Inorder Traversal (Sorted Order): ");
    inorder();

    return 0;
}

/*
    //Input
    Enter number of nodes: 5
    Enter data: 5
    Enter data: 15
    Enter data: 8
    Enter data: 3
    Enter data: 1 

    //Output
    Inorder Traversal (Sorted Order): 1 3 5 8 15


    Tree
                            [100| head |NULL](600)
                            /
                        [200| 5 |300](100)
                         /             \
        [500| 3 | 100](200)           [400| 15 | 600](300)          
                /                           /
    [600| 1 | 400](500)              [100| 8 | 300](400)
        
*/