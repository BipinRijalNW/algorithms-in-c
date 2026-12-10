#include "list.h"

#include <stdio.h>
#include <stdlib.h>

List *list_new(void)
{
    List *list = (List *)malloc(sizeof(List));
    if (list) {
        list->head = NULL;
        list->length = 0;
    }
    return list;
}

void list_free(List *list)
{
    if (!list)
        return;
    ListNode *node = list->head;
    while (node) {
        ListNode *next = node->next;
        free(node);
        node = next;
    }
    free(list);
}

int list_push_front(List *list, int value)
{
    ListNode *node = (ListNode *)malloc(sizeof(ListNode));
    if (!node)
        return 0;
    node->value = value;
    node->next = list->head;
    list->head = node;
    list->length++;
    return 1;
}

int list_push_back(List *list, int value)
{
    ListNode *node = (ListNode *)malloc(sizeof(ListNode));
    if (!node)
        return 0;
    node->value = value;
    node->next = NULL;

    if (!list->head) {
        list->head = node;
    } else {
        ListNode *cur = list->head;
        while (cur->next)
            cur = cur->next;
        cur->next = node;
    }
    list->length++;
    return 1;
}

int list_pop_front(List *list, int *out)
{
    if (!list->head)
        return 0;
    ListNode *node = list->head;
    *out = node->value;
    list->head = node->next;
    free(node);
    list->length--;
    return 1;
}

int list_remove(List *list, int value)
{
    ListNode **link = &list->head;
    while (*link) {
        if ((*link)->value == value) {
            ListNode *dead = *link;
            *link = dead->next;
            free(dead);
            list->length--;
            return 1;
        }
        link = &(*link)->next;
    }
    return 0;
}

int list_contains(const List *list, int value)
{
    for (ListNode *cur = list->head; cur; cur = cur->next)
        if (cur->value == value)
            return 1;
    return 0;
}

int list_length(const List *list)
{
    return list->length;
}

void list_reverse(List *list)
{
    ListNode *prev = NULL;
    ListNode *cur = list->head;
    while (cur) {
        ListNode *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    list->head = prev;
}

void list_print(const List *list)
{
    printf("[ ");
    for (ListNode *cur = list->head; cur; cur = cur->next)
        printf("%d ", cur->value);
    printf("]\n");
}
