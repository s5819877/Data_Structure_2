#define _CRT_SECURE_NO_WARNINGS

#include <string.h>
#include "A16_Search.h"

int name_compare(const char* a, const char* b, long long* cmp_count)
{
    (*cmp_count)++;
    return strcmp(a, b);
}

int sequential_search(const Student* arr, int n, const char* key,
    int* out_idx, int max_out, long long* cmp_count)
{
    int found = 0;
    int i;

    for (i = 0; i < n; i++) {
        if (name_compare(arr[i].name, key, cmp_count) == 0) {
            if (out_idx != NULL && found < max_out) out_idx[found] = i;
            found++;
        }
    }
    return found;
}

static void swap_student(Student* a, Student* b)
{
    Student t = *a;
    *a = *b;
    *b = t;
}

static void median_of_three(Student* arr, int lo, int hi, long long* cmp_count)
{
    int mid = lo + (hi - lo) / 2;

    if (name_compare(arr[mid].name, arr[lo].name, cmp_count) < 0)
        swap_student(&arr[mid], &arr[lo]);
    if (name_compare(arr[hi].name, arr[lo].name, cmp_count) < 0)
        swap_student(&arr[hi], &arr[lo]);
    if (name_compare(arr[hi].name, arr[mid].name, cmp_count) < 0)
        swap_student(&arr[hi], &arr[mid]);
}

static int partition(Student* arr, int lo, int hi, long long* cmp_count)
{
    char pivot[NAME_LEN];
    int i = lo - 1;
    int j = hi + 1;

    median_of_three(arr, lo, hi, cmp_count);
    strcpy(pivot, arr[lo + (hi - lo) / 2].name);

    for (;;) {
        do { i++; } while (name_compare(arr[i].name, pivot, cmp_count) < 0);
        do { j--; } while (name_compare(arr[j].name, pivot, cmp_count) > 0);
        if (i >= j) return j;
        swap_student(&arr[i], &arr[j]);
    }
}

static void quick_sort_range(Student* arr, int lo, int hi, long long* cmp_count)
{
    while (lo < hi) {
        int p = partition(arr, lo, hi, cmp_count);
        if (p - lo < hi - p) {
            quick_sort_range(arr, lo, p, cmp_count);
            lo = p + 1;
        }
        else {
            quick_sort_range(arr, p + 1, hi, cmp_count);
            hi = p;
        }
    }
}

void quick_sort(Student* arr, int n, long long* cmp_count)
{
    if (n > 1) quick_sort_range(arr, 0, n - 1, cmp_count);
}

int binary_search(const Student* arr, int n, const char* key,
    int* out_idx, int max_out, long long* cmp_count)
{
    int lo = 0, hi = n - 1;
    int hit = -1;
    int left, right, found, i;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int c = name_compare(key, arr[mid].name, cmp_count);
        if (c == 0) { hit = mid; break; }
        if (c < 0) hi = mid - 1;
        else       lo = mid + 1;
    }
    if (hit < 0) return 0;

    left = hit;
    while (left > 0 && name_compare(arr[left - 1].name, key, cmp_count) == 0)
        left--;
    right = hit;
    while (right < n - 1 && name_compare(arr[right + 1].name, key, cmp_count) == 0)
        right++;

    found = right - left + 1;
    if (out_idx != NULL) {
        for (i = 0; i < found && i < max_out; i++) out_idx[i] = left + i;
    }
    return found;
}