#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include "A18_Hash.h"

int hash_division(int key, int m)
{
    return key % m;
}

int hash_mid_square(int key, int m)
{
    unsigned long long sq = (unsigned long long)key * (unsigned long long)key;
    int mid = (int)((sq / 10000ULL) % 10000ULL);
    return mid % m;
}

int hash_folding(int key, int m)
{
    int part1 = key / 10000;
    int part2 = (key / 100) % 100;
    int part3 = key % 100;
    return (part1 + part2 + part3) % m;
}

int ht_init(HashTable* t, int m, int s, HashFunc hash)
{
    t->m = m;
    t->s = s;
    t->capacity = m * s;
    t->hash = hash;
    t->slot = calloc((size_t)t->capacity, sizeof(const Student*));
    return (t->slot == NULL) ? -1 : 0;
}

void ht_free(HashTable* t)
{
    free((void*)t->slot);
    t->slot = NULL;
    t->m = t->s = t->capacity = 0;
}

int ht_insert(HashTable* t, const Student* s, int* probe_len, int* collisions)
{
    int start = t->hash(s->id, t->m) * t->s;
    int i;

    *probe_len = 0;
    *collisions = 0;
    for (i = 0; i < t->capacity; i++) {
        int idx = (start + i) % t->capacity;
        (*probe_len)++;
        if (t->slot[idx] == NULL) {
            t->slot[idx] = s;
            return 1;
        }
        (*collisions)++;
    }
    return 0;
}

void ht_build(HashTable* t, const Student* arr, int n, InsertStats* st)
{
    int i;

    st->collisions = 0;
    st->max_probe = 0;
    st->overflow = 0;
    st->failed = 0;

    for (i = 0; i < n; i++) {
        int probe_len, col;
        int home = t->hash(arr[i].id, t->m);

        if (!ht_insert(t, &arr[i], &probe_len, &col)) {
            st->failed++;
            continue;
        }
        st->collisions += col;
        if (probe_len > st->max_probe) st->max_probe = probe_len;

        {
            int pos = (home * t->s + probe_len - 1) % t->capacity;
            if (pos / t->s != home) st->overflow++;
        }
    }
}

const Student* ht_search(const HashTable* t, int key, int* probes)
{
    int start = t->hash(key, t->m) * t->s;
    int i;

    *probes = 0;
    for (i = 0; i < t->capacity; i++) {
        int idx = (start + i) % t->capacity;
        (*probes)++;
        if (t->slot[idx] == NULL) return NULL;
        if (t->slot[idx]->id == key) return t->slot[idx];
    }
    return NULL;
}

const Student* binary_search_id(const Student* arr, int n, int key, int* comparisons)
{
    int lo = 0, hi = n - 1;

    *comparisons = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        (*comparisons)++;
        if (arr[mid].id == key) return &arr[mid];
        if (key < arr[mid].id) hi = mid - 1;
        else                   lo = mid + 1;
    }
    return NULL;
}