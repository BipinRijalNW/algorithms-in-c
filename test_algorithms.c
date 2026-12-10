/* Assertion tests for every structure and routine.
 * Run: ./tests   (exits non-zero if any check fails)
 */

#include <stdio.h>

#include "bst.h"
#include "hashtable.h"
#include "list.h"
#include "queue.h"
#include "searching.h"
#include "sorting.h"
#include "stack.h"

static int tests_run = 0;
static int tests_failed = 0;

#define CHECK(cond)                                                  \
    do {                                                             \
        tests_run++;                                                 \
        if (!(cond)) {                                               \
            tests_failed++;                                          \
            printf("FAIL at line %d: %s\n", __LINE__, #cond);       \
        }                                                            \
    } while (0)

static void test_list(void)
{
    List *list = list_new();
    int out;

    CHECK(list_push_back(list, 10));
    CHECK(list_push_back(list, 20));
    CHECK(list_push_back(list, 30));
    CHECK(list_push_front(list, 5));
    CHECK(list_length(list) == 4);
    CHECK(list_contains(list, 20));
    CHECK(!list_contains(list, 99));

    list_reverse(list);
    CHECK(list_pop_front(list, &out) && out == 30);
    CHECK(list_pop_front(list, &out) && out == 20);
    CHECK(list_remove(list, 10));
    CHECK(list_length(list) == 1);
    CHECK(list_pop_front(list, &out) && out == 5);
    CHECK(!list_pop_front(list, &out));
    list_free(list);
}

static void test_stack(void)
{
    Stack s;
    stack_init(&s);
    int out;

    CHECK(stack_empty(&s));
    CHECK(stack_push(&s, 1));
    CHECK(stack_push(&s, 2));
    CHECK(stack_push(&s, 3));
    CHECK(stack_peek(&s, &out) && out == 3);
    CHECK(stack_pop(&s, &out) && out == 3);
    CHECK(stack_pop(&s, &out) && out == 2);
    CHECK(stack_pop(&s, &out) && out == 1);
    CHECK(stack_empty(&s));
    CHECK(!stack_pop(&s, &out));
}

static void test_queue(void)
{
    Queue q;
    queue_init(&q);
    int out;

    CHECK(queue_empty(&q));
    for (int i = 1; i <= 4; i++)
        CHECK(queue_enqueue(&q, i));
    CHECK(queue_dequeue(&q, &out) && out == 1);      /* FIFO order */
    CHECK(queue_front(&q, &out) && out == 2);
    CHECK(queue_dequeue(&q, &out) && out == 2);
    CHECK(queue_dequeue(&q, &out) && out == 3);
    CHECK(queue_dequeue(&q, &out) && out == 4);
    CHECK(queue_empty(&q));

    /* wrap-around behaviour */
    for (int i = 0; i < QUEUE_MAX; i++)
        CHECK(queue_enqueue(&q, i));
    CHECK(queue_full(&q));
    CHECK(queue_dequeue(&q, &out) && out == 0);
    CHECK(queue_enqueue(&q, 500));
    CHECK(queue_dequeue(&q, &out) && out == 1);
}

static void test_bst(void)
{
    BstNode *root = NULL;
    int values[] = {50, 30, 70, 20, 40, 60, 80, 30};  /* last 30 is a duplicate */
    int out[16], n = 0;

    for (int i = 0; i < 8; i++)
        root = bst_insert(root, values[i]);

    n = 0;
    bst_inorder(root, out, &n);
    CHECK(n == 7);                                    /* duplicate ignored */
    CHECK(is_sorted(out, n));                         /* in-order is ascending */
    CHECK(out[0] == 20 && out[6] == 80);

    int lo, hi;
    CHECK(bst_min(root, &lo) && lo == 20);
    CHECK(bst_max(root, &hi) && hi == 80);
    CHECK(bst_height(root) == 3);
    CHECK(bst_search(root, 60) != NULL);
    CHECK(bst_search(root, 99) == NULL);

    n = 0;
    bst_postorder(root, out, &n);
    CHECK(n == 7);
    bst_free(root);
}

static void test_hashtable(void)
{
    HashTable ht;
    ht_init(&ht);
    int out;

    CHECK(ht_put(&ht, 1, 100));
    CHECK(ht_put(&ht, 17, 200));
    CHECK(ht_put(&ht, 33, 300));       /* collides with 1 in bucket 1 */
    CHECK(ht_get(&ht, 33, &out) && out == 300);
    CHECK(ht_put(&ht, 1, 111));        /* update */
    CHECK(ht_get(&ht, 1, &out) && out == 111);
    CHECK(ht_contains(&ht, 17));
    CHECK(ht_remove(&ht, 17));
    CHECK(!ht_contains(&ht, 17));
    CHECK(ht_get(&ht, 1, &out) && out == 111);  /* bucket still intact */
    ht_free(&ht);
}

static void check_sort(void (*sort)(int *, int), const char *name)
{
    int a[] = {38, 27, 43, 3, 9, 82, 10, 1};
    int expected[] = {1, 3, 9, 10, 27, 38, 43, 82};
    int n = 8;

    sort(a, n);
    CHECK(is_sorted(a, n));
    for (int i = 0; i < n; i++)
        if (a[i] != expected[i]) {
            printf("FAIL: %s produced wrong order\n", name);
            tests_failed++;
            tests_run++;
            return;
        }
}

static void test_sorting(void)
{
    check_sort(bubble_sort, "bubble_sort");
    check_sort(insertion_sort, "insertion_sort");
    check_sort(selection_sort, "selection_sort");
    check_sort(merge_sort, "merge_sort");
    check_sort(quick_sort, "quick_sort");

    /* a single-element and empty array must be safe */
    int one[] = {7};
    quick_sort(one, 1);
    merge_sort(one, 1);
    CHECK(one[0] == 7);
}

static void test_searching(void)
{
    int a[] = {3, 9, 10, 27, 38, 43, 82};
    int n = 7;

    CHECK(linear_search(a, n, 38) == 4);
    CHECK(linear_search(a, n, 99) == -1);
    CHECK(binary_search(a, n, 3) == 0);      /* first element */
    CHECK(binary_search(a, n, 82) == 6);     /* last element */
    CHECK(binary_search(a, n, 27) == 3);
    CHECK(binary_search(a, n, 30) == -1);    /* in-range miss */
}

int main(void)
{
    test_list();
    test_stack();
    test_queue();
    test_bst();
    test_hashtable();
    test_sorting();
    test_searching();

    printf("%d check(s), %d failure(s)\n", tests_run, tests_failed);
    return tests_failed != 0;
}
