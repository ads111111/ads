#include <stdio.h>
#include <stdlib.h>

// Treap Node
struct Node {
    int key;
    int priority;
    struct Node *left, *right;
};

// Create Node
struct Node* createNode(int key, int priority) {
    struct Node* temp = (struct Node*)malloc(sizeof(struct Node));

    temp->key = key;
    temp->priority = priority;
    temp->left = temp->right = NULL;

    return temp;
}

// Right Rotation
struct Node* rotateRight(struct Node* y) {
    struct Node* x = y->left;
    struct Node* T = x->right;

    x->right = y;
    y->left = T;

    return x;
}

// Left Rotation
struct Node* rotateLeft(struct Node* x) {
    struct Node* y = x->right;
    struct Node* T = y->left;

    y->left = x;
    x->right = T;

    return y;
}

// Insert Node
struct Node* insert(struct Node* root, int key, int priority) {

    // BST insertion
    if(root == NULL)
        return createNode(key, priority);

    if(key < root->key) {
        root->left = insert(root->left, key, priority);

        // Heap property
        if(root->left->priority > root->priority)
            root = rotateRight(root);
    }
    else if(key > root->key) {
        root->right = insert(root->right, key, priority);

        // Heap property
        if(root->right->priority > root->priority)
            root = rotateLeft(root);
    }

    return root;
}

// Delete Node
struct Node* deleteNode(struct Node* root, int key) {

    if(root == NULL)
        return root;

    // Search key
    if(key < root->key)
        root->left = deleteNode(root->left, key);

    else if(key > root->key)
        root->right = deleteNode(root->right, key);

    else {

        // Node found

        // No child
        if(root->left == NULL && root->right == NULL) {
            free(root);
            root = NULL;
        }

        // One child
        else if(root->left == NULL) {
            struct Node* temp = root;
            root = root->right;
            free(temp);
        }

        else if(root->right == NULL) {
            struct Node* temp = root;
            root = root->left;
            free(temp);
        }

        // Two children
        else {

            // Rotate higher priority child upward
            if(root->left->priority > root->right->priority) {
                root = rotateRight(root);
                root->right = deleteNode(root->right, key);
            }
            else {
                root = rotateLeft(root);
                root->left = deleteNode(root->left, key);
            }
        }
    }

    return root;
}

// Search Node
void search(struct Node* root, int key) {

    if(root == NULL) {
        printf("Key not found!\n");
        return;
    }

    if(key == root->key) {
        printf("Key found with Priority = %d\n", root->priority);
        return;
    }

    if(key < root->key)
        search(root->left, key);
    else
        search(root->right, key);
}

// Inorder Traversal
void inorder(struct Node* root) {

    if(root != NULL) {
        inorder(root->left);

        printf("(Key=%d Priority=%d)\n",
                root->key, root->priority);

        inorder(root->right);
    }
}

// Main Function
int main() {

    struct Node* root = NULL;
    int choice, key, priority;

    while(1) {

        printf("\n--- TREAP MENU ---\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Search\n");
        printf("4. Display (Inorder)\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                printf("Enter Key: ");
                scanf("%d", &key);

                printf("Enter Priority: ");
                scanf("%d", &priority);

                root = insert(root, key, priority);
                break;

            case 2:
                printf("Enter key to delete: ");
                scanf("%d", &key);

                root = deleteNode(root, key);
                break;

            case 3:
                printf("Enter key to search: ");
                scanf("%d", &key);

                search(root, key);
                break;

            case 4:
                printf("\nInorder Traversal:\n");
                inorder(root);
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}