#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include "A17_Search.h"

int total_compare(int a, int b, long long* cmp_count)
{
    (*cmp_count)++;
    return (a > b) - (a < b);
}

static void expand_duplicates(const Student* arr, int n, int hit, int key, SearchResult* r)
{
    int left = hit, right = hit;

    while (left > 0 && total_compare(arr[left - 1].total, key, &r->cmp_dup) == 0)
        left--;
    while (right < n - 1 && total_compare(arr[right + 1].total, key, &r->cmp_dup) == 0)
        right++;
    r->first = left;
    r->last = right;
}

static void init_result(SearchResult* r)
{
    r->first = r->last = -1;
    r->cmp_search = r->cmp_dup = 0;
    r->probes = 0;
}

void binary_search_total(const Student* arr, int n, int key, SearchResult* r)
{
    int lo = 0, hi = n - 1;

    init_result(r);
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int c;

        r->probes++;
        c = total_compare(key, arr[mid].total, &r->cmp_search);
        if (c == 0) {
            expand_duplicates(arr, n, mid, key, r);
            return;
        }
        if (c < 0) hi = mid - 1;
        else       lo = mid + 1;
    }
}

void interpolation_search_total(const Student* arr, int n, int key, SearchResult* r)
{
    int lo = 0, hi = n - 1;

    init_result(r);
    while (lo <= hi) {
        int pos, c;

        if (total_compare(key, arr[lo].total, &r->cmp_search) < 0) return;
        if (total_compare(key, arr[hi].total, &r->cmp_search) > 0) return;

        if (total_compare(arr[lo].total, arr[hi].total, &r->cmp_search) == 0) {
            pos = lo;
        }
        else {
            pos = lo + (int)((long long)(key - arr[lo].total) * (hi - lo)
                / (arr[hi].total - arr[lo].total));
        }

        r->probes++;
        c = total_compare(key, arr[pos].total, &r->cmp_search);
        if (c == 0) {
            expand_duplicates(arr, n, pos, key, r);
            return;
        }
        if (c < 0) hi = pos - 1;
        else       lo = pos + 1;
    }
}

int build_index(const Student* arr, int n, int m, IndexTable* t)
{
    int i;

    if (m < 1) m = 1;
    if (m > n) m = n;
    t->entry = malloc(sizeof(IndexEntry) * (size_t)m);
    t->m = 0;
    if (t->entry == NULL) return -1;

    for (i = 0; i < m; i++) {
        int start = (int)((long long)i * n / m);
        int end = (int)((long long)(i + 1) * n / m);
        t->entry[i].start = start;
        t->entry[i].max_total = arr[end - 1].total;
    }
    t->m = m;
    return 0;
}

void free_index(IndexTable* t)
{
    free(t->entry);
    t->entry = NULL;
    t->m = 0;
}

void indexed_search(const Student* arr, int n, const IndexTable* t, int key, IndexResult* r)
{
    int b, i;

    r->first = r->last = -1;
    r->cmp_index = r->cmp_block = 0;

    for (b = 0; b < t->m; b++) {
        if (total_compare(key, t->entry[b].max_total, &r->cmp_index) <= 0) break;
    }
    if (b == t->m) return;

    for (i = t->entry[b].start; i < n; i++) {
        int c = total_compare(arr[i].total, key, &r->cmp_block);
        if (c < 0) continue;
        if (c > 0) break;
        if (r->first < 0) r->first = i;
        r->last = i;
    }
}