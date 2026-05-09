#ifndef LINKEDLIST_H
#define LINKEDLIST_H

typedef struct ListNode /* Generic linked list node */
{
    void* data;
    struct ListNode* next;
} ListNode;

typedef struct /* Structure of Linked Lists */
{
    ListNode* head;
} LinkedList;

LinkedList* create_List(void);
void insert_First(LinkedList* list, void* data);
void* remove_First(LinkedList* list);
int is_Empty(LinkedList* list);
void free_List(LinkedList* list);

#endif
