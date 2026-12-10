#ifndef SEARCHING_H
#define SEARCHING_H

/* Searching routines. binary_search requires a sorted array. */

int linear_search(const int *a, int n, int value);   /* index or -1 */
int binary_search(const int *a, int n, int value);   /* O(log n) */

#endif
