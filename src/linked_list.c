#include <stdio.h>
#include <stdlib.h>
#include "linked_list.h"

LinkedList *ll_create(void) {
    LinkedList *list = malloc(sizeof(LinkedList));
    list->head = NULL;
    list->size = 0;
    return list;
}

void ll_destroy(LinkedList *list) {
    Node *cur = list->head;
    while (cur) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    free(list);
}

void ll_push_front(LinkedList *list, int data) {
    Node *node = malloc(sizeof(Node));
    node->data = data;
    node->next = list->head;
    list->head = node;
    list->size++;
}

void ll_push_back(LinkedList *list, int data) {
    Node *node = malloc(sizeof(Node));
    node->data = data;
    node->next = NULL;

    if (!list->head) {
        list->head = node;
    } else {
        Node *cur = list->head;
        while (cur->next) cur = cur->next;
        cur->next = node;
    }
    list->size++;
}

int ll_pop_front(LinkedList *list) {
    if (!list->head) {
        fprintf(stderr, "ll_pop_front: list is empty\n");
        return -1;
    }
    Node *tmp = list->head;
    int data = tmp->data;
    list->head = tmp->next;
    free(tmp);
    list->size--;
    return data;
}

int ll_remove(LinkedList *list, int data) {
    Node *cur = list->head;
    Node *prev = NULL;

    while (cur) {
        if (cur->data == data) {
            if (prev) prev->next = cur->next;
            else list->head = cur->next;
            free(cur);
            list->size--;
            return 1;
        }
        prev = cur;
        cur = cur->next;
    }
    return 0;
}

int ll_contains(LinkedList *list, int data) {
    Node *cur = list->head;
    while (cur) {
        if (cur->data == data) return 1;
        cur = cur->next;
    }
    return 0;
}

void ll_print(LinkedList *list) {
    printf("LinkedList [%d]: ", list->size);
    Node *cur = list->head;
    while (cur) {
        printf("%d", cur->data);
        if (cur->next) printf(" -> ");
        cur = cur->next;
    }
    printf(" -> NULL\n");
}
