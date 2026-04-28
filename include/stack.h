#ifndef STACK_H
#define STACK_H

#define STACK_MAX 1024

typedef struct {
    int data[STACK_MAX];
    int top;
} Stack;

Stack *stack_create(void);
void   stack_destroy(Stack *s);
void   stack_push(Stack *s, int data);
int    stack_pop(Stack *s);
int    stack_peek(Stack *s);
int    stack_is_empty(Stack *s);
int    stack_is_full(Stack *s);
int    stack_size(Stack *s);

#endif
