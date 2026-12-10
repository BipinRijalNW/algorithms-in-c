#include "stack.h"

void stack_init(Stack *s)
{
    s->top = 0;
}

int stack_push(Stack *s, int value)
{
    if (s->top >= STACK_MAX)
        return 0;
    s->data[s->top++] = value;
    return 1;
}

int stack_pop(Stack *s, int *out)
{
    if (s->top == 0)
        return 0;
    *out = s->data[--s->top];
    return 1;
}

int stack_peek(const Stack *s, int *out)
{
    if (s->top == 0)
        return 0;
    *out = s->data[s->top - 1];
    return 1;
}

int stack_empty(const Stack *s)
{
    return s->top == 0;
}
