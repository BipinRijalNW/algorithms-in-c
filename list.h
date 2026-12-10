#ifndef LIST_H
#define LIST_H

/* Singly linked list. */

typedef struct ListNode {
    int value;
    struct ListNode *next;
} ListNode;

typedef struct {
    ListNode *head;
    int length;
} List;

List *list_new(void);
void list_free(List *list);

int list_push_front(List *list, int value);   /* O(1) */
int list_push_back(List *list, int value);    /* O(n): no tail pointer kept */
int list_pop_front(List *list, int *out);     /* 1 on success, 0 if empty */
int list_remove(List *list, int value);       /* removes the first match */
int list_contains(const List *list, int value);
int list_length(const List *list);
void list_reverse(List *list);
void list_print(const List *list);

#endif
