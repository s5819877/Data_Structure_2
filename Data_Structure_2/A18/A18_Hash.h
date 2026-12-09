#ifndef A18_HASH_H
#define A18_HASH_H

#include "A18_Student.h"

typedef int (*HashFunc)(int key, int m);

int hash_division(int key, int m);

int hash_mid_square(int key, int m);

int hash_folding(int key, int m);

typedef struct {
    int             m;
    int             s;
    int             capacity;
    HashFunc        hash;
    const Student** slot;
} HashTable;

typedef struct {
    long long collisions;
    int       max_probe;
    int       overflow;
    int       failed;
} InsertStats;

int  ht_init(HashTable* t, int m, int s, HashFunc hash);
void ht_free(HashTable* t);

int  ht_insert(HashTable* t, const Student* s, int* probe_len, int* collisions);

void ht_build(HashTable* t, const Student* arr, int n, InsertStats* st);

const Student* ht_search(const HashTable* t, int key, int* probes);

const Student* binary_search_id(const Student* arr, int n, int key, int* comparisons);

#endif