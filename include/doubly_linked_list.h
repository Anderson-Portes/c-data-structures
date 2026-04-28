#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

typedef struct DNode {
    int data;
    struct DNode *prev;
    struct DNode *next;
} DNode;

typedef struct {
    DNode *head;
    DNode *tail;
    int size;
} DoublyLinkedList;

DoublyLinkedList *dll_create(void);
void              dll_destroy(DoublyLinkedList *list);
void              dll_push_front(DoublyLinkedList *list, int data);
void              dll_push_back(DoublyLinkedList *list, int data);
int               dll_pop_front(DoublyLinkedList *list);
int               dll_pop_back(DoublyLinkedList *list);
int               dll_remove(DoublyLinkedList *list, int data);
void              dll_print(DoublyLinkedList *list);
void              dll_print_reverse(DoublyLinkedList *list);

#endif
