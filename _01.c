/*
    Binary Threaded Tree 
    Is used to perform Traversal without using resursion thus saving extra Stack Space Complexity
*/

#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
    int lbit, rbit;
};

struct node *head = NULL, *root = NULL;

void insert(int n) {
    struct node *temp, *nptr;
    char dir;

    int flag = 0;
    if (head == NULL) {
        head = (struct node *)malloc(sizeof(struct node));
        head->left = head;
        head->right = head;
        head->lbit = 0;
        head->rbit = 1;
    }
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

    temp = head->left;

    while (flag == 0) {
        printf("Enter direction from %d (l/r): ", temp->data);
        scanf(" %c", &dir);

        if (dir == 'l') {
            if (temp->lbit == 1) {//left child exits
                temp = temp->left;
            } else {
                nptr = (struct node *)malloc(sizeof(struct node));
                nptr->data = n;
                nptr->left = temp->left;
                nptr->right = temp;
                nptr->lbit = 0;
                nptr->rbit = 0;

                temp->left = nptr;
                temp->lbit = 1;
                flag = 1;
            }
        }
        else if (dir == 'r') {
            if (temp->rbit == 1) {//right child exits
                temp = temp->right;
            } else {
                nptr = (struct node *)malloc(sizeof(struct node));
                nptr->data = n;
                nptr->right = temp->right;
                nptr->left = temp;
                nptr->lbit = 0;
                nptr->rbit = 0;

                temp->right = nptr;
                temp->rbit = 1;
                flag = 1;
            }
        }
        else {
            printf("Invalid direction! Enter l or r.\n");
        }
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

void inorder(int n) {
    struct node *temp = head->left;
    int count = 0;

    while (temp->lbit == 1)
        temp = temp->left;

    while (temp != head && count < n) {
        printf("%d ", temp->data);
        temp = in_successor(temp);
        count++;
    }
    printf("\n");
}

int main() {
    int num_nodes, n;

    printf("Enter number of nodes to insert: ");
    scanf("%d", &num_nodes);

    for (int i = 0; i < num_nodes; i++) {
        printf("Enter data: ");
        scanf("%d", &n);
        insert(n);
    }

    printf("Inorder traversal: ");
    inorder(num_nodes);

    return 0;
}
/*
    //Input
    Enter number of nodes to insert: 4
    Enter data: 5
    Enter data: 15
    Enter direction from 5 (l/r): l
    Enter data: 2
    Enter direction from 5 (l/r): r
    Enter data: 1
    Enter direction from 5 (l/r): l
    Enter direction from 15 (l/r): r

    //Output
    Inorder traversal: 15 1 5 2 


    Tree
                            [100| head |NULL](500)
                            /
                        [200| 5 |300](100)
                         /         \
        [500| 15 | 400](200)       [100| 15 | 500](300)          
                    \
                    [200| 1 | 100](400)
        
*/
