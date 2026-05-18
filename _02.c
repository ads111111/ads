#include <stdio.h>
#include <stdlib.h>

struct node{
    int data;
    struct node* left;
    struct node* right;
};

struct node* createNode(int val){
    struct node* root=(struct node*)malloc(sizeof(struct node));
    root->data=val;
    root->left=NULL;
    root->right=NULL;
    return root;
}

struct node* insertNode(struct node* root,int val){
    if(root==NULL){
        return createNode(val);
    }
    if(root->data<val){
        root->right=insertNode(root->right,val);
    }
    else if(root->data>val){
        root->left=insertNode(root->left,val);
    }
    return root;
}
void inorder(struct node* root){
    if(root==NULL){
        return;
    }
    inorder(root->left);
    printf("%d ",root->data);
    inorder(root->right);
}
struct node* findMin(struct node* root){
    while (root->left!=NULL)
    {
        root=root->left;
    }
    return root;
}
struct node* deleteNode(struct node* root,int val){
    if(root==NULL){
        printf("Node not found!");
        return root;
    }
    if (root->data>val)
    {
        root->left=deleteNode(root->left,val);
    }
    else if (root->data<val)
    {
        root->right=deleteNode(root->right,val);
    }
    else
    {
        if (root->left==NULL && root->right==NULL)
        {
            free(root);
            return NULL;
        }
        else if (root->left==NULL)
        {
            struct node* temp=root->right;
            free(root);
            return temp;
        }
        else if (root->right==NULL)
        {
            struct node* temp=root->left;
            free(root);
            return temp;
        }
        else{
            struct node* temp=findMin(root->right);
            root->data=temp->data;
            root->right=deleteNode(root->right,temp->data);
        }
    }
}
int main(){
    int data;
    struct node* root=NULL;

    int choice;

    do
    {
        printf("\nEnter your choice \n1.Insert \n2.Display \n3.Delete \n4.Exit\n");
        scanf("%d",&choice);
        switch (choice)
        {
        case 1:
            printf("Enter the data to Insert:");
            scanf("%d",&data);
            root=insertNode(root,data);
            break;
        case 2:
            inorder(root);
            break;
        case 3:
            printf("Enter the data to Delete:");
            scanf("%d",&data);
            root=deleteNode(root,data);
            break;
        case 4:
            printf("Exiting");
            break;
        
        default:
            printf("!Invalid Choice");
            break;
        }
    } while (choice!=4);
    
    return 0;
}