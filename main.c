#include<stdio.h>
#include<stdlib.h>
#include"students.h"
#include"linked_list.h"
#include"bst.h"
#include"files.h"
#include<string.h>

int saved=0, updated=0;

Student Create_student(){
  Student NewStud;
  printf("Enter ID, GPA, and level of student respectively\n");
  scanf("%d %f %d",&NewStud.id,&NewStud.gpa,&NewStud.level);
  printf("Enter name of student\n");
  getchar();
  fgets(NewStud.name,sizeof(NewStud.name),stdin);
  NewStud.name[strcspn(NewStud.name, "\n")] = 0;
  return NewStud;
}

void Print_Stud_Info(Student* data){
    printf("--------------INFO--------------\n");
    printf("ID: %d, Name: %s, GPA: %f, Level: %d\n",data->id,data->name,data->gpa,data->level);
}

void Print_Menu(){  
    printf("\n=============Menu=============\n");
    printf("\n1. Add new student\n2. Search student\n3. Display all students\n4. Delete student\n5. Update Record\n6. Save to file\n7. Load from file\n8. Exit\n");
}

void Actions(int choice,BSTNode** root, LLNode** head){
    switch (choice)
    {
    case 1:{
        printf("\n-----------ADD NEW STUDENT----------\n");
        Student NewStud=Create_student();
        if(Search_BST(*root,NewStud.id)==NULL){
            Insert_BST(root, NewStud );
            Add_LL(head, NewStud);
            updated=1;
            printf("\nINSERTED SUCCESS\n");
            break;
        }
        else printf("ID TAKEN\n");
        break;
    }
    case 2:{
        printf("\n---------SEARCH------------\n");
        int id;
        printf("Enter the id of the student\n");
        scanf("%d",&id);
        LLNode* temp1=Search_LL(*head,id);
        if(temp1!=NULL) Print_Stud_Info(&(temp1)->data);
        else printf("NOT FOUND\n");
        break;
    }
    case 3:{
        printf("-----------DISPLAY ALL STUDENTS----------");
        printf("\n---------From BST-----------------\n");
        Display_BST(*root);
        printf("----------From LL--------------\n");
        Display_LL(*head);
        break;
    }
    case 4:{
        int id;
        printf("-----------DELETE STUDENT------------'\n");
        printf("Enter id:\n");
        scanf("%d",&id);
        if(Delete_BST(root,id)==0) printf("Deleted from BST\n");
        if(Delete_LL(head,id)==0) printf("Deleted from LL\n");
        updated=1;
        break;
    }
    case 5:{
        int id;
        printf("--------------UPDATE RECORD------------------\n");
        printf("Enter ID\n");
        scanf("%d",&id);
        LLNode* temp=Search_LL(*head,id);
        if(temp==NULL){
            printf("NOT FOUND");
            break;
        }
        Print_Stud_Info(&(temp)->data);
        printf("\nEnter New GPA, new Level repectively.\n!Incase old data is not to be changed still input the old one\n");
        float gpa; int level; char name[MAX_NAME];
        scanf("%f %d",&gpa,&level);
        getchar();
        printf("Enter new name\n");
        fgets(name,sizeof(name),stdin);
        name[strcspn(name, "\n")] = 0;
        if(Update_BST(*root,id,gpa,name,level)==0) printf("SUCCESS on BST\n");
        if(Update_LL(*head,id,name,gpa,level)==0)
        printf("SUCCESS on LL\n");
        updated=1;
        break;
    }
    case 6:
            printf("--------------SAVE TO FILE------------------\n");
            if(Save_to_file(*head)){
                printf("Saved Sucess\n");
            }
        break;
    case 7:
            if(Read_file(head,root)){
                printf("Loaded Sucess\n");
            }
        
        break;
    
    default:
        printf("!Invalid choice\n");
        break;
    }
}

int main(){

    LLNode* head=NULL;
    BSTNode* root=NULL;
     int choice;
    do{
        Print_Menu();
        scanf("%d",&choice);
        Actions(choice,&root,&head);

    }while(choice!=8);

    Free_BST(&root);
    Free_LL(&head);

    printf("Thank u for testing from vigilanttea\n");
    
    return 0;
}