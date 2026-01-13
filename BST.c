#include<stdio.h>
#include<stdlib.h>
struct Node{
    int data;
    struct Node*left;
    struct Node*right;
};
struct Node*newNode(int value){
    struct Node*node=(struct Node*)malloc(sizeof(struct Node));
    node->data=value;
    node->left=node->right=NULL;
    return node;
}
struct Node*insert(struct Node*root,int value){
    if (root==NULL)return newNode(value);
    if (value<root->data){
        root->left=insert(root->left,value);
    }
    else if(value>root->data){
        root->right=insert(root->right,value);
    }
    return root;
}
void inorder(struct Node*root){
    if (root!=  NULL){
        inorder(root->left);
        printf("%d ",root->data);
        inorder(root->right);
    }
}
void preorder(struct Node*root){
    if (root!=NULL){
        printf("%d ",root->data);
        preorder(root->left);
        preorder(root->right);
    }
}
void postorder(struct Node*root){
    if (root!=NULL){
        postorder(root->left);
        postorder(root->right);
        printf("%d ",root->data);
    }
}
int height(struct Node*root){
    if (root==NULL)return -1;
    int l=height(root->left);
    int r=height(root->right);
    if (l>r){
        return l+1;
    }
    else{
        return r+1;
    }
}
int countNodes(struct Node*root){
    if (root==NULL){
        return 0;
    }
    else{
        return 1+countNodes(root->left)+countNodes(root->right);
    }
}
int searchele(struct Node*root,int key,int pos){
    if (root==NULL){
        return -1;
        }
    if (root->data==key){
        return pos;
    }
    int lf=searchele(root->left,key,2*pos);
    if (lf!=-1){
        return lf;
    }
    return searchele(root->right,key,2*pos+1);
}
struct Node*minNode(struct Node*root){
    struct Node*current=root;
    while(current && current->left !=NULL){
        current=current->left;
    }
    return current;
}
struct Node*deleteNode(struct Node*root,int key){
    if (root==NULL)return root;
    if (key<root->data){
        root->left=deleteNode(root->left,key);
    }
    else if(key>root->data){
        root->right=deleteNode(root->right,key);
    }
    else{
        if (root->left==NULL){
            struct Node*temp=root->right;
            free(root);
            return temp;
        }
        if (root->right==NULL){
            struct Node*temp=root->left;
            free(root);
            return temp;
        }
        struct Node*temp=minNode(root->right);
        root->data=temp->data;
        return deleteNode(root->right,key);
    }
    return root;
}
int main(){
    struct Node*root=NULL;
    int select,value;
    while(1){
        printf("SELECT THE OPTION:\n");
        scanf("%d",&select);
        switch(select){
            case 1:
            printf("Insert:\n");
            scanf("%d",&value);
            root=insert(root,value);
            break;
            case 2:
            printf("Inorder:\n");
            inorder(root);
            printf("\n");
            break;
            case 3:
            printf("Preorder:\n");
            preorder(root);
            printf("\n");
            break;
            case 4:
            printf("Postorder:\n");
            postorder(root);
            printf("\n");
            break;
            case 5:
            printf("Height:%d\n",height(root));
            break;
            case 6:
            printf("Total Nodes:%d\n",countNodes(root));
            break;
            case 7:
            printf("Search element:\n");
            scanf("%d",&value);
            int pos=searchele(root,value,1);
            if (pos!=-1){
                printf("%d is found at %d\n",value,pos);
            }
            else{
                printf("Not Found");   
            }
              break;
              case 8:
              printf("Delete:\n");
              scanf("%d",&value);
              root=deleteNode(root,value);
              break;
            case 0:
            exit(0);
            default:
            printf("Invalid");
            break;
        }
    }
return 0;
}