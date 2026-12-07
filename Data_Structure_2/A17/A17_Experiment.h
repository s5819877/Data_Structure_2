#ifndef A17_EXPERIMENT_H
#define A17_EXPERIMENT_H

#include "A17_Student.h"

#define SCORE_MIN      0
#define SCORE_MAX      300
#define SUCCESS_START  15
#define SUCCESS_STEP   10
#define SUCCESS_END    285
#define REPEAT         1000
#define BUILD_REPEAT   1000
#define SWEEP_MAX_M    2000

typedef struct {
    int* key;
    int* exists;
    int  count;
    int  success_count;
} KeyList;

int  build_keys(const Student* sorted, int n, KeyList* keys);
void free_keys(KeyList* keys);

void print_distribution(const Student* sorted, int n);

void run_experiment1(const Student* sorted, int n, const KeyList* keys);

int  run_experiment2(const Student* sorted, int n, const KeyList* keys);

#endif