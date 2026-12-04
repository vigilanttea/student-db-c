# Student Database

A console-based student record management system written in C. The project stores records in an AVL self-balancing binary search tree and a singly linked list, keeping both structures synchronized.

## Features

- **Add new students** using ID, GPA, level, and name.
- **Prevent duplicate IDs** by checking the BST before insertion.
- **Search students** by ID through the linked list.
- **Display all records** through both the BST (sorted in ascending ID order) and linked list.
- **Delete students** from both the BST and linked list.
- **Update records** by changing a student's GPA, level, and name in both structures.
- **AVL balancing** for BST insertion and deletion.
- **Save records** to `records.txt`.
- **Load records** from `records.txt` and reconstruct both data structures.
- **Menu-driven interface** for continuous interaction.
- **Automatic memory cleanup** when the program exits.

## Student Information

Each student record contains:

- ID
- Name
- GPA
- Level

## Project Files

| File | Purpose |
|---|---|
| `main.c` | Menu interface and application operations |
| `students.h` | Student data structure |
| `linked_list.c` / `linked_list.h` | Linked-list operations |
| `bst.c` / `bst.h` | AVL tree operations |
| `files.c` / `files.h` | File save and load operations |
| `records.txt` | Stored student records |

## Build and Run

From the project directory, compile all source files:

```bash
gcc -Wall -Wextra -g main.c linked_list.c bst.c files.c -o studentsdb
```

Run the program:

```bash
./studentsdb
```

## Menu

1. Add a new student
2. Search for a student by ID
3. Display all students
4. Delete a student
5. Update a student record
6. Save records to file
7. Load records from file
8. Exit

## Record File Format

Records are stored in `records.txt` using the following format:

```text
ID:GPA:LEVEL:NAME
```

Example:

```text
101:3.75:2:Ahmed
```

by vigilanttea. Thanks for testing
