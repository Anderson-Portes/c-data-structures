#ifndef HEAP_H
#define HEAP_H

#define HEAP_MAX 1024

typedef struct {
    int data[HEAP_MAX];
    int size;
    int is_min_heap; /* 1 = min-heap, 0 = max-heap */
} Heap;

Heap *heap_create(int is_min_heap);
void  heap_destroy(Heap *h);
void  heap_insert(Heap *h, int data);
int   heap_extract(Heap *h);
int   heap_peek(Heap *h);
int   heap_is_empty(Heap *h);
int   heap_size(Heap *h);

#endif
