#include <stdio.h>
#include <stdlib.h>


struct node{
    int ht,val;
    struct node* left;
    struct node* right;
};
struct node* root=NULL;
struct node* insert(struct node* T,int val);
int height(struct node* T);
int BF(struct node* T);

struct node * rightrotation(struct node* temp);
struct node * leftrotation(struct node* temp);

struct node* LL(struct node* temp);
struct node* RR(struct node* temp);
struct node* LR(struct node* temp);
struct node* RL(struct node* temp);

void inorder(struct node* T);

struct node* create(int n){
    int val;
    for(int i=0;i<n;i++){
        printf("Enter value: ");
        scanf("%d",&val);
        root=insert(root,val);
    }
    return root;
}
struct node* insert(struct node* T,int val){
    if(T==NULL){
        T=(struct node*)(malloc(sizeof(struct node)));
        T->val=val;
        T->left=NULL;
        T->right=NULL;
        T->ht=0;
        return T;
    }
    else if(val<T->val){
        T->left=insert(T->left,val);
        if(BF(T)==2){
            if(val < T->left->val){
                T = LL(T);
            }
            else{
                T = LR(T);
            }
        }
    }
    else if(val>T->val){
        T->right=insert(T->right,val);
        if(BF(T)==-2){
            if(val > T->right->val){
                T = RR(T);
            }
            else{
                T = RL(T);
            }
        }
    }
    T->ht=height(T);
    return T;
}
int height(struct node* T){
    int lh;
    int rh;
    if(T==NULL){
        return 0;
    }
    if(T->left==NULL){
        lh=0;
    }
    else{
        lh=1+height(T->left);
    }
    if(T->right==NULL){
        rh=0;
    }
    else{
        rh=1+height(T->right);
    }
    if (lh>rh)
    {
        return lh;
    }
    else{
        return rh;
    }
}
int BF(struct node* T){
    int lh;
    int rh;
    if(T==NULL){
        return 0;
    }
    if(T->left==NULL){
        lh=0;
    }
    else{
        lh=1+height(T->left);
    }
    if(T->right==NULL){
        rh=0;
    }
    else{
        rh=1+height(T->right);
    }
    return lh-rh;
}

struct node * rightrotation(struct node* temp){
    struct node* ptr;
    ptr=temp->left;
    temp->left=ptr->right;
    ptr->right=temp;
    temp->ht = height(temp);
    ptr->ht = height(ptr);
    return ptr;
}
struct node * leftrotation(struct node* temp){
    struct node* ptr;
    ptr=temp->right;
    temp->right=ptr->left;
    ptr->left=temp;
    temp->ht = height(temp);
    ptr->ht = height(ptr);
    return ptr;
}
struct node* LL(struct node* temp){
    return rightrotation(temp);
}
struct node* RR(struct node* temp){
    return leftrotation(temp);
}
struct node* LR(struct node* temp){
    struct node*T=temp;
    T->left=leftrotation(temp->left);
    T=rightrotation(temp);
    return T;
}
struct node* RL(struct node* temp){
    struct node*T=temp;
    T->right=rightrotation(temp->right);
    T=leftrotation(temp);
    return T;
}
void inorder(struct node* T){
    if(T != NULL){
        inorder(T->left);
        printf("%d ", T->val);
        inorder(T->right);
    }
}

struct node* deletion(struct node* T,int val){
    if(T==NULL){
        return NULL;
    }
    else if (val<T->val)
    {
        T->left=deletion(T->left,val);
        if(BF(T)==-2){
            if(BF(T->right) <= 0){
                T = RR(T);
            }
            else{
                T = RL(T);
            }
        }
    }
    else if (val>T->val)
    {
        T->right=deletion(T->right,val);
        if(BF(T)==2){
            if(BF(T->left) >= 0){
                T = LL(T);
            }
            else{
                T = LR(T);
            }
        }
    }
    else
    {
        struct node *temp;

        if(T->right!=NULL){
            temp = T->right;
            while(temp->left != NULL){
                temp = temp->left;
            }
            T->val = temp->val;
            T->right = deletion(T->right,temp->val);
            if(BF(T)==2){
                if(BF(T->left) >= 0){
                    T = LL(T);
                }
                else{
                    T = LR(T);
                }
            }
        }
        else
        {
            return T->left;
        }
    }
    T->ht = height(T);
    return T;
}

int main(){
    int n;
    printf("Enter n: ");
    scanf("%d",&n);
    create(n);
    inorder(root);

    int val;
    printf("\nEnter number to delete: ");
    scanf("%d",&val);
    root=deletion(root,val);
    inorder(root);
    return 0;
}

/*
    //Input
    Enter n: 9
    Enter value: 14
    Enter value: 11
    Enter value: 17
    Enter value: 7
    Enter value: 12
    Enter value: 53
    Enter value: 4
    Enter value: 8
    Enter value: 13
    4 7 8 11 12 13 14 17 53 
    Enter number to delete: 53

    //Output
    4 7 8 11 12 13 14 17 

                        Before deletion

                            14
                           /  \
                        11      17
                       /  \       \
                      7    12      53
                    /   \    \     
                   4     8     13


                        After deletion

                                  11
                                /    \
                               7      14
                              / \    /  \
                             4   8  12   17
                                      \
                                       13
*/

