#ifndef LINKED_LIST_H
#define LINKED_LIST_H

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    int size;
} LinkedList;

LinkedList *ll_create(void);
void        ll_destroy(LinkedList *list);
void        ll_push_front(LinkedList *list, int data);
void        ll_push_back(LinkedList *list, int data);
int         ll_pop_front(LinkedList *list);
int         ll_remove(LinkedList *list, int data);
int         ll_contains(LinkedList *list, int data);
void        ll_print(LinkedList *list);

#endif
