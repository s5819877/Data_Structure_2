#ifndef A16_SEARCH_H
#define A16_SEARCH_H

#include "A16_Student.h"

int  name_compare(const char* a, const char* b, long long* cmp_count);

int  sequential_search(const Student* arr, int n, const char* key,
    int* out_idx, int max_out, long long* cmp_count);

void quick_sort(Student* arr, int n, long long* cmp_count);

int  binary_search(const Student* arr, int n, const char* key,
    int* out_idx, int max_out, long long* cmp_count);

#endif