#ifndef A17_SEARCH_H
#define A17_SEARCH_H

#include "A17_Student.h"

int total_compare(int a, int b, long long* cmp_count);

typedef struct {
    int       first, last;
    long long cmp_search;
    long long cmp_dup;
    int       probes;
} SearchResult;

void binary_search_total(const Student* arr, int n, int key, SearchResult* r);
void interpolation_search_total(const Student* arr, int n, int key, SearchResult* r);

typedef struct {
    int max_total;
    int start;
} IndexEntry;

typedef struct {
    IndexEntry* entry;
    int         m;
} IndexTable;

typedef struct {
    int       first, last;
    long long cmp_index;
    long long cmp_block;
} IndexResult;

int  build_index(const Student* arr, int n, int m, IndexTable* t);
void free_index(IndexTable* t);

void indexed_search(const Student* arr, int n, const IndexTable* t, int key, IndexResult* r);

#endif