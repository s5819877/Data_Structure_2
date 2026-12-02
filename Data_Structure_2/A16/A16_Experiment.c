#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "A16_Experiment.h"
#include "A16_Search.h"

static const int K_POINTS[] = {
    1, 5, 10, 15, 20, 21, 22, 25, 30, 40, 50,
    100, 200, 500, 1000, 2000, 5000, 10000
};
#define K_POINT_COUNT ((int)(sizeof(K_POINTS) / sizeof(K_POINTS[0])))

static unsigned int rng_state = EXP_SEED;
static unsigned int next_rand(void)
{
    unsigned int x = rng_state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rng_state = x;
    return x;
}

int build_queries(const StudentList* students, int count, QueryList* q)
{
    int i;

    q->names = malloc(sizeof(*q->names) * (size_t)count);
    q->count = 0;
    if (q->names == NULL) return -1;

    rng_state = EXP_SEED;
    for (i = 0; i < count; i++) {
        const char* base = students->data[next_rand() % (unsigned)students->size].name;

        if ((int)(next_rand() % 100) < EXP_EXIST_PERCENT) {
            strcpy(q->names[i], base);
        }
        else {
            snprintf(q->names[i], NAME_LEN, "%.*sQx", NAME_LEN - 3, base);
        }
    }
    q->count = count;
    return 0;
}

void free_queries(QueryList* q)
{
    free(q->names);
    q->names = NULL;
    q->count = 0;
}

static int cmp_int(const void* a, const void* b)
{
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

static int same_result(const Student* orig, const int* si, int sc,
    const Student* sorted, const int* bi, int bc,
    int* ids_a, int* ids_b)
{
    int i;
    if (sc != bc) return 0;
    for (i = 0; i < sc; i++) {
        ids_a[i] = orig[si[i]].id;
        ids_b[i] = sorted[bi[i]].id;
    }
    qsort(ids_a, (size_t)sc, sizeof(int), cmp_int);
    qsort(ids_b, (size_t)bc, sizeof(int), cmp_int);
    return memcmp(ids_a, ids_b, sizeof(int) * (size_t)sc) == 0;
}

int run_experiment(const Student* original, const Student* sorted, int n,
    long long sort_cmp, const QueryList* q)
{
    int* seq_idx = malloc(sizeof(int) * (size_t)n);
    int* bin_idx = malloc(sizeof(int) * (size_t)n);
    int* ids_a = malloc(sizeof(int) * (size_t)n);
    int* ids_b = malloc(sizeof(int) * (size_t)n);
    long long seq_total = 0;
    long long bin_search_total = 0;
    int crossover_k = -1;
    int exist_cnt = 0;
    int point = 0;
    int k;

    if (!seq_idx || !bin_idx || !ids_a || !ids_b) {
        fprintf(stderr, "메모리 할당 실패\n");
        free(seq_idx); free(bin_idx); free(ids_a); free(ids_b);
        return -1;
    }

    printf("\nComparison Results\n");
    printf("(N = %d students, Quick Sort comparisons = %lld)\n\n", n, sort_cmp);
    printf("%-8s %15s %18s   %s\n", "K", "Sequential", "Quick + Binary", "Better");
    printf("----------------------------------------------------------\n");

    for (k = 1; k <= q->count; k++) {
        const char* key = q->names[k - 1];
        long long seq_cmp = 0, bin_cmp = 0;
        int sc = sequential_search(original, n, key, seq_idx, n, &seq_cmp);
        int bc = binary_search(sorted, n, key, bin_idx, n, &bin_cmp);
        long long bin_total;

        if (!same_result(original, seq_idx, sc, sorted, bin_idx, bc, ids_a, ids_b)) {
            fprintf(stderr, "검색 결과 불일치: \"%s\" (seq=%d, bin=%d)\n", key, sc, bc);
            free(seq_idx); free(bin_idx); free(ids_a); free(ids_b);
            return -1;
        }
        if (sc > 0) exist_cnt++;

        seq_total += seq_cmp;
        bin_search_total += bin_cmp;
        bin_total = sort_cmp + bin_search_total;

        if (crossover_k < 0 && bin_total < seq_total) crossover_k = k;

        if (point < K_POINT_COUNT && k == K_POINTS[point]) {
            printf("%-8d %15lld %18lld   %s\n", k, seq_total, bin_total,
                bin_total < seq_total ? "Quick+Binary" :
                bin_total > seq_total ? "Sequential" : "Tie");
            point++;
        }
    }

    printf("----------------------------------------------------------\n");
    printf("검색 이름 %d개 중 존재하는 이름: %d개, 존재하지 않는 이름: %d개\n",
        q->count, exist_cnt, q->count - exist_cnt);
    printf("모든 검색에서 두 방법의 결과가 일치함\n");
    if (crossover_k > 0)
        printf("역전 지점: K = %d 부터 Quick + Binary 의 총 비교 횟수가 더 적음\n",
            crossover_k);
    else
        printf("역전 지점: K <= %d 범위에서는 역전되지 않음\n", q->count);
    printf("검색 1회당 평균 비교 횟수: Sequential = %.2f, Binary = %.2f\n",
        (double)seq_total / q->count, (double)bin_search_total / q->count);

    free(seq_idx); free(bin_idx); free(ids_a); free(ids_b);
    return 0;
}