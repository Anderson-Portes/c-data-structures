#include <stdio.h>
#include <stdlib.h>
#include "doubly_linked_list.h"

DoublyLinkedList *dll_create(void) {
    DoublyLinkedList *list = malloc(sizeof(DoublyLinkedList));
    list->head = list->tail = NULL;
    list->size = 0;
    return list;
}

void dll_destroy(DoublyLinkedList *list) {
    DNode *cur = list->head;
    while (cur) {
        DNode *next = cur->next;
        free(cur);
        cur = next;
    }
    free(list);
}

void dll_push_front(DoublyLinkedList *list, int data) {
    DNode *node = malloc(sizeof(DNode));
    node->data = data;
    node->prev = NULL;
    node->next = list->head;

    if (list->head) list->head->prev = node;
    else list->tail = node;

    list->head = node;
    list->size++;
}

void dll_push_back(DoublyLinkedList *list, int data) {
    DNode *node = malloc(sizeof(DNode));
    node->data = data;
    node->next = NULL;
    node->prev = list->tail;

    if (list->tail) list->tail->next = node;
    else list->head = node;

    list->tail = node;
    list->size++;
}

int dll_pop_front(DoublyLinkedList *list) {
    if (!list->head) {
        fprintf(stderr, "dll_pop_front: list is empty\n");
        return -1;
    }
    DNode *tmp = list->head;
    int data = tmp->data;
    list->head = tmp->next;
    if (list->head) list->head->prev = NULL;
    else list->tail = NULL;
    free(tmp);
    list->size--;
    return data;
}

int dll_pop_back(DoublyLinkedList *list) {
    if (!list->tail) {
        fprintf(stderr, "dll_pop_back: list is empty\n");
        return -1;
    }
    DNode *tmp = list->tail;
    int data = tmp->data;
    list->tail = tmp->prev;
    if (list->tail) list->tail->next = NULL;
    else list->head = NULL;
    free(tmp);
    list->size--;
    return data;
}

int dll_remove(DoublyLinkedList *list, int data) {
    DNode *cur = list->head;
    while (cur) {
        if (cur->data == data) {
            if (cur->prev) cur->prev->next = cur->next;
            else list->head = cur->next;
            if (cur->next) cur->next->prev = cur->prev;
            else list->tail = cur->prev;
            free(cur);
            list->size--;
            return 1;
        }
        cur = cur->next;
    }
    return 0;
}

void dll_print(DoublyLinkedList *list) {
    printf("DoublyLinkedList [%d]: NULL <-> ", list->size);
    DNode *cur = list->head;
    while (cur) {
        printf("%d", cur->data);
        if (cur->next) printf(" <-> ");
        cur = cur->next;
    }
    printf(" <-> NULL\n");
}

void dll_print_reverse(DoublyLinkedList *list) {
    printf("DoublyLinkedList reversed: NULL <-> ");
    DNode *cur = list->tail;
    while (cur) {
        printf("%d", cur->data);
        if (cur->prev) printf(" <-> ");
        cur = cur->prev;
    }
    printf(" <-> NULL\n");
}
