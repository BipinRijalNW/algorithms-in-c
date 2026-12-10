#include "queue.h"

void queue_init(Queue *q)
{
    q->head = 0;
    q->count = 0;
}

int queue_enqueue(Queue *q, int value)
{
    if (q->count >= QUEUE_MAX)
        return 0;
    q->data[(q->head + q->count) % QUEUE_MAX] = value;
    q->count++;
    return 1;
}

int queue_dequeue(Queue *q, int *out)
{
    if (q->count == 0)
        return 0;
    *out = q->data[q->head];
    q->head = (q->head + 1) % QUEUE_MAX;
    q->count--;
    return 1;
}

int queue_front(const Queue *q, int *out)
{
    if (q->count == 0)
        return 0;
    *out = q->data[q->head];
    return 1;
}

int queue_empty(const Queue *q)
{
    return q->count == 0;
}

int queue_full(const Queue *q)
{
    return q->count >= QUEUE_MAX;
}
