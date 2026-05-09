/* To implement linked list in this program and for understanting I have refered the code from 'Learn C' to write my own code, "Linked lists - Learn C - Free Interactive C Tutorial
”, https://www.learn-c.org/en/Linked_lists */

#include <stdio.h>
#include <stdlib.h>
#include "linkedlist.h"

/* Creating and initializing an empty linked list. Returns a pointer to the new LinkedList structure. */
LinkedList* create_List(void)
{
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));  /* Allocating memory to the LinkedList */
    list->head = NULL;  /* Initializing the head pointer to NULL */
    return list;
}

void insert_First(LinkedList* list, void* data)
{
    ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));  /* Allocating memory for the new node */
    newNode->data = data;  /* Assigning the data to the new node */
    newNode->next = list->head;  /* Pointing new node to current head */
    list->head = newNode;  /* Updating the head to the new node */
}

void* remove_First(LinkedList* list)
{
    void* data = NULL;
    ListNode* temp;
    
    if (list->head != NULL)  /* Checking if the list is not empty */
    {
        temp = list->head;  /* Storing the current head node */
        data = temp->data;  /* Retrieving data to return */
        list->head = list->head->next;  /* Moving head to the next node */
        free(temp);  /* Freeing the removed node */
    }
    
    return data;  /* Returning the data of the removed node */
}

int is_Empty(LinkedList* list)
{
    return (list->head == NULL);  
}

void free_List(LinkedList* list)
{
    ListNode* current = list->head;
    ListNode* temp;
    
    while (current != NULL)  /* Traversing through the list */
    {
        temp = current;  /* Storing the current node */
        current = current->next;  /* Moving to next node */
        free(temp->data);  /* Freeing the data inside the node */
        free(temp);  /* Freeing the node itself */
    }
    
    free(list);  /* Freeing the linked list structure */
}
