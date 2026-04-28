#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

Stack *stack_create(void) {
    Stack *s = malloc(sizeof(Stack));
    s->top = -1;
    return s;
}

void stack_destroy(Stack *s) {
    free(s);
}

void stack_push(Stack *s, int data) {
    if (stack_is_full(s)) {
        fprintf(stderr, "stack_push: stack overflow\n");
        return;
    }
    s->data[++s->top] = data;
}

int stack_pop(Stack *s) {
    if (stack_is_empty(s)) {
        fprintf(stderr, "stack_pop: stack underflow\n");
        return -1;
    }
    return s->data[s->top--];
}

int stack_peek(Stack *s) {
    if (stack_is_empty(s)) {
        fprintf(stderr, "stack_peek: stack is empty\n");
        return -1;
    }
    return s->data[s->top];
}

int stack_is_empty(Stack *s) {
    return s->top == -1;
}

int stack_is_full(Stack *s) {
    return s->top == STACK_MAX - 1;
}

int stack_size(Stack *s) {
    return s->top + 1;
}
