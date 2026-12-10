#ifndef SORTING_H
#define SORTING_H

/* Sorting routines for integer arrays. All sort in place. */

void bubble_sort(int *a, int n);       /* O(n^2) */
void insertion_sort(int *a, int n);   /* O(n^2), fast on nearly sorted data */
void selection_sort(int *a, int n);    /* O(n^2) */
void merge_sort(int *a, int n);        /* O(n log n) */
void quick_sort(int *a, int n);        /* O(n log n) average */

int is_sorted(const int *a, int n);

#endif
