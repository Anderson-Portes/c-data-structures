#ifndef QUEUE_H
#define QUEUE_H

#define QUEUE_MAX 1024

typedef struct {
    int data[QUEUE_MAX];
    int front;
    int rear;
    int size;
} Queue;

Queue *queue_create(void);
void   queue_destroy(Queue *q);
void   queue_enqueue(Queue *q, int data);
int    queue_dequeue(Queue *q);
int    queue_peek(Queue *q);
int    queue_is_empty(Queue *q);
int    queue_is_full(Queue *q);
int    queue_size(Queue *q);

#endif
