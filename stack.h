#ifndef STACK_H
#define STACK_H

/* Array-based stack (LIFO). */

#define STACK_MAX 100

typedef struct {
    int data[STACK_MAX];
    int top;                       /* number of items on the stack */
} Stack;

void stack_init(Stack *s);
int stack_push(Stack *s, int value);   /* 0 if full */
int stack_pop(Stack *s, int *out);     /* 0 if empty */
int stack_peek(const Stack *s, int *out);
int stack_empty(const Stack *s);

#endif
