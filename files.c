#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"linked_list.h"
#include"files.h"
#include"students.h"
#include"bst.h"

int Save_to_file(LLNode* head)
{
    if(!head) return 0;

    FILE* f=fopen("records.txt","w");
    if(!f) {
        printf("file creation failed\n");
        return 0;
    }

    while(head){
        Student s=head->data;
        fprintf(f,"%d:%.2f:%d:%s\n",s.id,s.gpa,s.level,s.name);
        head=head->next;
    }
    fclose(f);

    return 1;
}

int Read_file(LLNode** head,BSTNode** root)
{
    FILE* f=fopen("records.txt","r");
    if(!f){
        printf("File loading failed\n");
        return 0;
    }
    int i=0;
    while(1)
    {
        char line[100];
        if(!fgets(line,sizeof(line),f)) break;
        int id,lvl;
        float gpa; 
        char name[MAX_NAME];
        if(sscanf(line,"%d:%f:%d:%s",&id,&gpa,&lvl,name)!=4)
        {
            printf("Error reading line %d\n",i);
            continue;
        }

        Student s;
        s.id=id, s.gpa=gpa, s.level=lvl, strcpy(s.name,name);
        Add_LL(head,s);
        Insert_BST(root,s);
    }
    fclose(f);
    return 1;
}