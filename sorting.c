#include "sorting.h"

#include <stdlib.h>

static void swap(int *x, int *y)
{
    int t = *x;
    *x = *y;
    *y = t;
}

void bubble_sort(int *a, int n)
{
    for (int pass = 0; pass < n - 1; pass++) {
        int swapped = 0;
        for (int i = 0; i < n - 1 - pass; i++) {
            if (a[i] > a[i + 1]) {
                swap(&a[i], &a[i + 1]);
                swapped = 1;
            }
        }
        if (!swapped)
            break;                      /* already sorted */
    }
}

void insertion_sort(int *a, int n)
{
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

void selection_sort(int *a, int n)
{
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[min])
                min = j;
        if (min != i)
            swap(&a[i], &a[min]);
    }
}

static void merge(int *a, int lo, int mid, int hi, int *tmp)
{
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi)
        tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    while (i <= mid)
        tmp[k++] = a[i++];
    while (j <= hi)
        tmp[k++] = a[j++];
    for (k = lo; k <= hi; k++)
        a[k] = tmp[k];
}

static void merge_rec(int *a, int lo, int hi, int *tmp)
{
    if (lo >= hi)
        return;
    int mid = lo + (hi - lo) / 2;
    merge_rec(a, lo, mid, tmp);
    merge_rec(a, mid + 1, hi, tmp);
    merge(a, lo, mid, hi, tmp);
}

void merge_sort(int *a, int n)
{
    if (n < 2)
        return;
    int *tmp = (int *)malloc((size_t)n * sizeof(int));
    if (!tmp)
        return;                          /* out of memory: leave unsorted */
    merge_rec(a, 0, n - 1, tmp);
    free(tmp);
}

static int partition(int *a, int lo, int hi)
{
    int pivot = a[hi];                   /* Lomuto partition */
    int i = lo - 1;
    for (int j = lo; j < hi; j++) {
        if (a[j] <= pivot) {
            i++;
            swap(&a[i], &a[j]);
        }
    }
    swap(&a[i + 1], &a[hi]);
    return i + 1;
}

static void quick_rec(int *a, int lo, int hi)
{
    if (lo >= hi)
        return;
    int p = partition(a, lo, hi);
    quick_rec(a, lo, p - 1);
    quick_rec(a, p + 1, hi);
}

void quick_sort(int *a, int n)
{
    if (n > 1)
        quick_rec(a, 0, n - 1);
}

int is_sorted(const int *a, int n)
{
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i])
            return 0;
    return 1;
}
