#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

Queue *queue_create(void) {
    Queue *q = malloc(sizeof(Queue));
    q->front = 0;
    q->rear  = 0;
    q->size  = 0;
    return q;
}

void queue_destroy(Queue *q) {
    free(q);
}

void queue_enqueue(Queue *q, int data) {
    if (queue_is_full(q)) {
        fprintf(stderr, "queue_enqueue: queue is full\n");
        return;
    }
    q->data[q->rear] = data;
    q->rear = (q->rear + 1) % QUEUE_MAX;
    q->size++;
}

int queue_dequeue(Queue *q) {
    if (queue_is_empty(q)) {
        fprintf(stderr, "queue_dequeue: queue is empty\n");
        return -1;
    }
    int data = q->data[q->front];
    q->front = (q->front + 1) % QUEUE_MAX;
    q->size--;
    return data;
}

int queue_peek(Queue *q) {
    if (queue_is_empty(q)) {
        fprintf(stderr, "queue_peek: queue is empty\n");
        return -1;
    }
    return q->data[q->front];
}

int queue_is_empty(Queue *q) {
    return q->size == 0;
}

int queue_is_full(Queue *q) {
    return q->size == QUEUE_MAX;
}

int queue_size(Queue *q) {
    return q->size;
}
