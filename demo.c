/* Algorithms in C - guided tour of every structure and routine.
 * Semester III coursework project (BIT201, BIT programme, Tribhuvan University).
 */

#include <stdio.h>

#include "bst.h"
#include "hashtable.h"
#include "list.h"
#include "queue.h"
#include "searching.h"
#include "sorting.h"
#include "stack.h"

static void demo_list(void)
{
    printf("=== Linked list ===\n");
    List *list = list_new();
    list_push_back(list, 10);
    list_push_back(list, 20);
    list_push_back(list, 30);
    list_push_front(list, 5);
    printf("after pushes:        ");
    list_print(list);
    list_reverse(list);
    printf("after reverse:       ");
    list_print(list);
    int out;
    list_pop_front(list, &out);
    printf("popped front:        %d\n", out);
    list_remove(list, 20);
    printf("after removing 20:   ");
    list_print(list);
    list_free(list);
}

static void demo_stack(void)
{
    printf("\n=== Stack ===\n");
    Stack s;
    stack_init(&s);
    for (int i = 1; i <= 5; i++)
        stack_push(&s, i * 11);
    int out;
    stack_peek(&s, &out);
    printf("top of the stack:    %d\n", out);
    printf("popping:             ");
    while (stack_pop(&s, &out))
        printf("%d ", out);
    printf("\n");
}

static void demo_queue(void)
{
    printf("\n=== Queue ===\n");
    Queue q;
    queue_init(&q);
    for (int i = 1; i <= 5; i++)
        queue_enqueue(&q, i * 10);
    int out;
    queue_front(&q, &out);
    printf("front of the queue:  %d\n", out);
    printf("dequeuing:           ");
    while (queue_dequeue(&q, &out))
        printf("%d ", out);
    printf("\n");
}

static void demo_bst(void)
{
    printf("\n=== Binary search tree ===\n");
    BstNode *root = NULL;
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    int out[16], n = 0;
    for (int i = 0; i < 7; i++)
        root = bst_insert(root, values[i]);

    n = 0;
    bst_inorder(root, out, &n);
    printf("in-order:            ");
    for (int i = 0; i < n; i++)
        printf("%d ", out[i]);
    printf("\n");

    n = 0;
    bst_preorder(root, out, &n);
    printf("pre-order:           ");
    for (int i = 0; i < n; i++)
        printf("%d ", out[i]);
    printf("\n");

    int lo, hi;
    bst_min(root, &lo);
    bst_max(root, &hi);
    printf("min / max / height:  %d / %d / %d\n", lo, hi, bst_height(root));
    bst_free(root);
}

static void demo_hashtable(void)
{
    printf("\n=== Hash table ===\n");
    HashTable ht;
    ht_init(&ht);
    ht_put(&ht, 1, 100);
    ht_put(&ht, 17, 200);
    ht_put(&ht, 33, 300);            /* 33 collides with 1 in bucket 1 */
    int out;
    ht_get(&ht, 17, &out);
    printf("get(17):             %d\n", out);
    ht_put(&ht, 17, 999);            /* update */
    ht_get(&ht, 17, &out);
    printf("after update get(17):%d\n", out);
    ht_remove(&ht, 17);
    printf("contains(17):        %s\n", ht_contains(&ht, 17) ? "yes" : "no");
    ht_free(&ht);
}

static void demo_sorting(void)
{
    printf("\n=== Sorting ===\n");
    int original[] = {38, 27, 43, 3, 9, 82, 10};
    int a[7], n = 7;

    void (*sorts[5])(int *, int) = {bubble_sort, insertion_sort,
                                    selection_sort, merge_sort, quick_sort};
    const char *names[5] = {"bubble", "insertion", "selection",
                            "merge", "quick"};
    for (int s = 0; s < 5; s++) {
        for (int i = 0; i < n; i++)
            a[i] = original[i];
        sorts[s](a, n);
        printf("%-10s result:  ", names[s]);
        for (int i = 0; i < n; i++)
            printf("%d ", a[i]);
        printf(" (%s)\n", is_sorted(a, n) ? "sorted" : "FAILED");
    }
}

static void demo_searching(void)
{
    printf("\n=== Searching ===\n");
    int a[] = {3, 9, 10, 27, 38, 43, 82};
    int n = 7;
    printf("linear_search(43):   index %d\n", linear_search(a, n, 43));
    printf("binary_search(43):   index %d\n", binary_search(a, n, 43));
    printf("binary_search(99):   index %d\n", binary_search(a, n, 99));
}

int main(void)
{
    demo_list();
    demo_stack();
    demo_queue();
    demo_bst();
    demo_hashtable();
    demo_sorting();
    demo_searching();
    return 0;
}
