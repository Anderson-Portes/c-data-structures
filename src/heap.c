#include <stdio.h>
#include <stdlib.h>
#include "heap.h"

Heap *heap_create(int is_min_heap) {
    Heap *h = malloc(sizeof(Heap));
    h->size = 0;
    h->is_min_heap = is_min_heap;
    return h;
}

void heap_destroy(Heap *h) {
    free(h);
}

static int has_priority(Heap *h, int a, int b) {
    return h->is_min_heap ? (a < b) : (a > b);
}

static void swap(int *a, int *b) {
    int tmp = *a; *a = *b; *b = tmp;
}

static void sift_up(Heap *h, int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (has_priority(h, h->data[i], h->data[parent])) {
            swap(&h->data[i], &h->data[parent]);
            i = parent;
        } else break;
    }
}

static void sift_down(Heap *h, int i) {
    while (1) {
        int best = i;
        int left  = 2 * i + 1;
        int right = 2 * i + 2;

        if (left  < h->size && has_priority(h, h->data[left],  h->data[best])) best = left;
        if (right < h->size && has_priority(h, h->data[right], h->data[best])) best = right;

        if (best == i) break;
        swap(&h->data[i], &h->data[best]);
        i = best;
    }
}

void heap_insert(Heap *h, int data) {
    if (h->size == HEAP_MAX) {
        fprintf(stderr, "heap_insert: heap is full\n");
        return;
    }
    h->data[h->size++] = data;
    sift_up(h, h->size - 1);
}

int heap_extract(Heap *h) {
    if (heap_is_empty(h)) {
        fprintf(stderr, "heap_extract: heap is empty\n");
        return -1;
    }
    int top = h->data[0];
    h->data[0] = h->data[--h->size];
    sift_down(h, 0);
    return top;
}

int heap_peek(Heap *h) {
    if (heap_is_empty(h)) {
        fprintf(stderr, "heap_peek: heap is empty\n");
        return -1;
    }
    return h->data[0];
}

int heap_is_empty(Heap *h) { return h->size == 0; }
int heap_size(Heap *h)     { return h->size; }
