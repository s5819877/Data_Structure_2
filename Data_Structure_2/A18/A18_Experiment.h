#ifndef A18_EXPERIMENT_H
#define A18_EXPERIMENT_H

#include "A18_Student.h"

#define MAIN_M        101
#define MAIN_S        2
#define SEARCH_REPEAT 1000000
#define RANDOM_SEED   20261207u

int run_experiment1(const Student* arr, int n);

int run_experiment2(const Student* arr, int n);

int run_experiment3(const Student* arr, int n);

#endif