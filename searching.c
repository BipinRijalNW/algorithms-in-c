#include "searching.h"

int linear_search(const int *a, int n, int value)
{
    for (int i = 0; i < n; i++)
        if (a[i] == value)
            return i;
    return -1;
}

int binary_search(const int *a, int n, int value)
{
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == value)
            return mid;
        if (a[mid] < value)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return -1;
}
