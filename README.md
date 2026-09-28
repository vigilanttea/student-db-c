# Student Record System in C
> by vigilanttea.

Implements the same Student record in two data structures to compare complexity:
Linked List (O(n)) vs AVL-balanced BST (O(log n))

AVL is implemented inside the BST module, not as a separate module.

Structure:
students.h       -> Student { int id; char name[MAX_NAME]; float gpa; int level; }
linked_list.h/.c -> LLNode { Student data; LLNode* next; }
bst.h/.c         -> BSTNode { Student data; int height; BSTNode *left, *right; }
                   Includes AVL: Get_Height, Get_Balance, Max, Left_Rotate, Right_Rotate
main.c           -> Create_student, menu, Count

Features:
- Add / Search / Display / Delete / Update - works on both LL and BST
- AVL self-balancing: LL, RR, LR, RL handled inside Insert_BST and Delete_BST
- Modular headers, malloc/free, Free_LL / Free_BST, -Wall clean

Build & Run:
gcc main.c linked_list.c bst.c -o students_db -Wall -Wextra
./students_db

Menu:
1. Add Student
2. Search by ID
3. Display All (Inorder for BST = sorted)
4. Delete by ID
5. Update GPA/Name/Level
6. Exit

v2 Notes:
- AVL logic lives in bst.h/.c

Author: vigilanttea
License: MIT
