#ifndef A16_EXPERIMENT_H
#define A16_EXPERIMENT_H

#include "A16_Student.h"

#define EXP_SEED          20261126u
#define EXP_EXIST_PERCENT 80
#define EXP_K_MAX         10000

typedef struct {
    char (*names)[NAME_LEN];
    int    count;
} QueryList;

int  build_queries(const StudentList* students, int count, QueryList* q);
void free_queries(QueryList* q);

int  run_experiment(const Student* original, const Student* sorted, int n,
    long long sort_cmp, const QueryList* q);

#endif