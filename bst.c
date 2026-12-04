#include"students.h"
#include"bst.h"
#include<stdlib.h>
#include<stdio.h>
#include<string.h>
//bst funtions

void Insert_BST(BSTNode** root, Student data){
    
    if(*root==NULL){
         BSTNode* NewStud=malloc(sizeof(BSTNode));
         NewStud->data.id=data.id;
         NewStud->data.gpa=data.gpa;
         NewStud->data.level=data.level;
         strcpy(NewStud->data.name,data.name);
         NewStud->height=0;
         NewStud->left=NULL;
         NewStud->right=NULL;
         *root=NewStud;         
    }
    
    if((*root)->data.id>data.id) Insert_BST(&(*root)->left,data);
    else if((*root)->data.id<data.id) Insert_BST(&(*root)->right,data);
    else return;
    
    (*root)->height=1+Max(Get_Height((*root)->left),Get_Height((*root)->right));

    int BF=Get_Height((*root)->left)-Get_Height((*root)->right);

    if(BF>1){
        if(data.id<(*root)->left->data.id) Right_Rotate(root);
        else{
            Left_Rotate(&(*root)->left);
            Right_Rotate(root);
        }
    }

    else if(BF<-1){
        if(data.id>(*root)->right->data.id) Left_Rotate(root);
        else{
            Right_Rotate(&(*root)->left);
            Left_Rotate(root);
        }
    }
    return;
}

void Display_BST(BSTNode* root){
    if(root==NULL) return;

    Display_BST(root->left);

    printf("================\n ID: %d\n Name:%s\n GPA:%f\n Level:%d\n",
        root->data.id,root->data.name,root->data.gpa,root->data.level);
    
    Display_BST(root->right);
}

BSTNode* Find_Min(BSTNode* root){
    if(root==NULL||root->left==NULL) return root;
    return Find_Min(root->left);
}


int Delete_BST(BSTNode** root, int id){
    if(*root==NULL) return -1;
    
    if((*root)->data.id>id)   Delete_BST(&(*root)->left,id);

    else if((*root)->data.id<id)  Delete_BST(&(*root)->right,id);

    else{
        BSTNode* temp=*root;
        if((*root)->left==NULL||(*root)->right==NULL){
            *root=(*root)->left?(*root)->left:(*root)->right;
            free(temp);
        }else{
        BSTNode* succ=Find_Min((*root)->right);
        (*root)->data=succ->data;
        Delete_BST(&(*root)->right,succ->data.id);
        }
    }
    if((*root)==NULL) return 0;
    int BF=Get_Height((*root)->left)-Get_Height((*root)->right);

    if(BF>1){
        if(Get_Height((*root)->left)>=Get_Height((*root)->right)) Right_Rotate(root);
        else{
            Left_Rotate(&(*root)->left);
            Right_Rotate(root);
        }
    }

    else if(BF<-1){
        if(Get_Height((*root)->left)>=Get_Height((*root)->right)) Left_Rotate(root);
        else{
            Right_Rotate(&(*root)->right);
            Left_Rotate(root);
        }
    }
    return 0;
    
}

BSTNode* Search_BST(BSTNode* root,int id){
    if(root==NULL) return NULL;
    if(root->data.id>id) return Search_BST(root->left,id);
    else if(root->data.id<id) return Search_BST(root->right,id);
    else return root;
}


int Update_BST(BSTNode* root,int id,float gpa, char name[MAX_NAME],int level){
   BSTNode* temp=Search_BST(root,id);
   if(temp==NULL) return 1;
   temp->data.gpa=gpa;
   temp->data.level=level;
   strcpy(temp->data.name,name);
   return 0;
}

void Free_BST(BSTNode** root){
     if(*root==NULL){
        return;
    }
    Free_BST(&(*root)->left);
    Free_BST(&(*root)->right);

    free(*root);
    *root=NULL;
}

void Left_Rotate(BSTNode** node){
    BSTNode* y=(*node)->right;
    BSTNode* temp=y->left;

    y->left=*node;
    (*node)->right=temp;

    (*node)->height=1+Max(Get_Height((*node)->left),Get_Height((*node)->right));
    y->height=1+Max(Get_Height(y->left),Get_Height(y->right));
    
    *node=y;
}

void Right_Rotate(BSTNode** node){
    BSTNode* x=(*node)->left;
    BSTNode* temp=x->right;

    x->right=*node;
    (*node)->left=temp;

    (*node)->height=1+1+Max(Get_Height((*node)->left),Get_Height((*node)->right));
    x->height=1+Max(Get_Height(x->left),Get_Height(x->right));
    
    *node=x;
}

int Get_Height(BSTNode* node){
    return node?node->height:0;
}

int Max(int a, int b){
    return a>b?a:b;
}

int Get_Balance(BSTNode* node){
    if(!node) return 0;
    return Get_Height(node->left)-Get_Height(node->right);
}