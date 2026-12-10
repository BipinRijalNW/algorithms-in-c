#ifndef QUEUE_H
#define QUEUE_H

/* Circular array queue (FIFO). */

#define QUEUE_MAX 100

typedef struct {
    int data[QUEUE_MAX];
    int head;                      /* index of the front item */
    int count;                     /* number of items stored */
} Queue;

void queue_init(Queue *q);
int queue_enqueue(Queue *q, int value);   /* 0 if full */
int queue_dequeue(Queue *q, int *out);    /* 0 if empty */
int queue_front(const Queue *q, int *out);
int queue_empty(const Queue *q);
int queue_full(const Queue *q);

#endif
