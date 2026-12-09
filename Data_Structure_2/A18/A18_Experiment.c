#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "A18_Experiment.h"
#include "A18_Hash.h"
#include "A18_Timer.h"

static volatile long long sink;

static const int PAIRS[][4] = {
    { 101, 2, 100, 2 },
    {  97, 2,  96, 2 },
    { 103, 2, 104, 2 },
    {  53, 4,  52, 4 },
    { 127, 2, 128, 2 }
};
#define PAIR_COUNT ((int)(sizeof(PAIRS) / sizeof(PAIRS[0])))

static int is_prime(int x)
{
    int d;
    if (x < 2) return 0;
    for (d = 2; d * d <= x; d++)
        if (x % d == 0) return 0;
    return 1;
}

static int build_and_print(const Student* arr, int n, int m, int s, long long* total)
{
    HashTable t;
    InsertStats st;

    if (ht_init(&t, m, s, hash_division) != 0) return -1;
    ht_build(&t, arr, n, &st);
    printf("%-5d %-5d %8d   %-10s %10lld %12d %10d\n", m, s, m * s,
        is_prime(m) ? "Prime" : "Non-Prime", st.collisions, st.max_probe, st.overflow);
    if (total) *total += st.collisions;
    ht_free(&t);
    return 0;
}

static void print_exp1_header(void)
{
    printf("%-5s %-5s %8s   %-10s %10s %12s %10s\n",
        "m", "s", "Capacity", "Type", "Collisions", "Max Probe", "Overflow");
    printf("--------------------------------------------------------------------\n");
}

int run_experiment1(const Student* arr, int n)
{
    long long prime_total = 0, non_total = 0;
    Student* pattern;
    int i;

    printf("\n[Experiment 1] Prime vs Non-Prime  (Hash: Division, H(id) = id mod m)\n\n");
    print_exp1_header();
    for (i = 0; i < PAIR_COUNT; i++) {
        if (build_and_print(arr, n, PAIRS[i][0], PAIRS[i][1], &prime_total) != 0) return -1;
        if (build_and_print(arr, n, PAIRS[i][2], PAIRS[i][3], &non_total) != 0) return -1;
        if (i == 0) printf("- - - - - - - - - - - - - - - - - - (추가 비교) - - - - - - - - - - -\n");
    }
    printf("--------------------------------------------------------------------\n");
    printf("%d쌍의 충돌 횟수 합계: Prime = %lld, Non-Prime = %lld\n",
        PAIR_COUNT, prime_total, non_total);
    printf("(Overflow: 홈 버킷이 가득 차서 다른 버킷의 슬롯에 저장된 키 수)\n");

    pattern = calloc((size_t)n, sizeof(Student));
    if (pattern == NULL) return -1;
    for (i = 0; i < n; i++) pattern[i].id = 100000 + 10 * i;

    printf("\n[Experiment 1 - 참고] 학번이 10 간격으로 규칙적인 경우 (100000, 100010, ..., %d)\n\n",
        100000 + 10 * (n - 1));
    print_exp1_header();
    build_and_print(pattern, n, 101, 2, NULL);
    build_and_print(pattern, n, 100, 2, NULL);
    free(pattern);
    return 0;
}

typedef struct {
    const char* name;
    HashFunc    fn;
} HashMethod;

static const HashMethod METHODS[] = {
    { "Division",   hash_division },
    { "Mid-Square", hash_mid_square },
    { "Folding",    hash_folding }
};
#define METHOD_COUNT ((int)(sizeof(METHODS) / sizeof(METHODS[0])))
#define HIST_MAX 5

int run_experiment2(const Student* arr, int n)
{
    const int m = MAIN_M, s = MAIN_S;
    InsertStats st[METHOD_COUNT];
    int* count[METHOD_COUNT];
    int hist[METHOD_COUNT][HIST_MAX + 1];
    int empty[METHOD_COUNT], maxcnt[METHOD_COUNT];
    double stddev[METHOD_COUNT];
    double mean = (double)n / m;
    int f, b, i;

    for (f = 0; f < METHOD_COUNT; f++) {
        HashTable t;
        double var = 0;

        if (ht_init(&t, m, s, METHODS[f].fn) != 0) return -1;
        ht_build(&t, arr, n, &st[f]);
        ht_free(&t);

        count[f] = calloc((size_t)m, sizeof(int));
        if (count[f] == NULL) return -1;
        for (i = 0; i < n; i++) count[f][METHODS[f].fn(arr[i].id, m)]++;

        memset(hist[f], 0, sizeof(hist[f]));
        empty[f] = maxcnt[f] = 0;
        for (b = 0; b < m; b++) {
            int c = count[f][b];
            hist[f][c > HIST_MAX ? HIST_MAX : c]++;
            if (c == 0) empty[f]++;
            if (c > maxcnt[f]) maxcnt[f] = c;
            var += (c - mean) * (c - mean);
        }
        stddev[f] = sqrt(var / m);
    }

    printf("\n[Experiment 2] Hash Functions  (m = %d, s = %d, Capacity = %d, Keys = %d)\n\n",
        m, s, m * s, n);
    printf("%-12s %10s %18s %10s\n", "Method", "Collisions", "Max Probe Length", "Overflow");
    printf("------------------------------------------------------\n");
    for (f = 0; f < METHOD_COUNT; f++)
        printf("%-12s %10lld %18d %10d\n", METHODS[f].name,
            st[f].collisions, st[f].max_probe, st[f].overflow);

    printf("\n[Bucket Key Density]  (버킷당 해시 키 개수, 평균 %.2f개)\n\n", mean);
    printf("%-12s %8s %12s %10s\n", "Method", "Empty", "Max in One", "Std.Dev");
    printf("------------------------------------------------------\n");
    for (f = 0; f < METHOD_COUNT; f++)
        printf("%-12s %8d %12d %10.3f\n", METHODS[f].name, empty[f], maxcnt[f], stddev[f]);

    printf("\n버킷당 키 개수별 버킷 수\n");
    printf("%-12s", "Keys/Bucket");
    for (i = 0; i <= HIST_MAX; i++) {
        if (i < HIST_MAX) printf("%8d", i);
        else              printf("%7d+", i);
    }
    printf("\n------------------------------------------------------\n");
    for (f = 0; f < METHOD_COUNT; f++) {
        printf("%-12s", METHODS[f].name);
        for (i = 0; i <= HIST_MAX; i++) printf("%8d", hist[f][i]);
        printf("\n");
    }

    for (f = 0; f < METHOD_COUNT; f++) {
        printf("\n%s - bucket key distribution (bucket: count)\n", METHODS[f].name);
        for (b = 0; b < m; b += 20) {
            int e = (b + 20 < m) ? b + 20 : m;
            printf("%3d-%3d |", b, e - 1);
            for (i = b; i < e; i++) printf("%3d", count[f][i]);
            printf("\n");
        }
        free(count[f]);
    }
    return 0;
}

static int cmp_by_id(const void* a, const void* b)
{
    const Student* x = (const Student*)a, * y = (const Student*)b;
    return (x->id > y->id) - (x->id < y->id);
}

static void print_found(const char* method, const Student* s)
{
    if (s == NULL) {
        printf("%s: 찾을 수 없음\n", method);
        return;
    }
    printf("%s\n", method);
    printf("  ID      : %d\n", s->id);
    printf("  Name    : %s\n", s->name);
    printf("  Korean  : %d\n", s->korean);
    printf("  English : %d\n", s->english);
    printf("  Math    : %d\n", s->math);
    printf("  Total   : %d\n", s->total);
}

int run_experiment3(const Student* arr, int n)
{
    HashTable t;
    InsertStats st;
    Student* sorted;
    const Student* rh, * rb;
    unsigned int x = RANDOM_SEED;
    int key, hp, bc, rep, i;
    double t0, t1, hash_ns, bin_ns, hash_all_ns, bin_all_ns;
    long long hp_sum = 0, bc_sum = 0;
    const int per_key = SEARCH_REPEAT / n;

    if (ht_init(&t, MAIN_M, MAIN_S, hash_division) != 0) return -1;
    ht_build(&t, arr, n, &st);
    sorted = malloc(sizeof(Student) * (size_t)n);
    if (sorted == NULL) { ht_free(&t); return -1; }
    memcpy(sorted, arr, sizeof(Student) * (size_t)n);
    qsort(sorted, (size_t)n, sizeof(Student), cmp_by_id);

    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    key = arr[x % (unsigned)n].id;

    printf("\n[Experiment 3] Search Performance\n\n");
    printf("Hash Table : Division, m = %d, s = %d\n", MAIN_M, MAIN_S);
    printf("Search Key : %d (임의 선택)\n\n", key);

    rh = ht_search(&t, key, &hp);
    rb = binary_search_id(sorted, n, key, &bc);
    print_found("Hash Search Result", rh);
    print_found("Binary Search Result", rb);
    printf("\n1회 검색 시 확인 횟수: Hash = 슬롯 %d개, Binary = 키 비교 %d회\n", hp, bc);

    for (rep = 0; rep < 1000; rep++) {
        sink += ht_search(&t, key, &hp)->id;
        sink += binary_search_id(sorted, n, key, &bc)->id;
    }

    t0 = now_ns();
    for (rep = 0; rep < SEARCH_REPEAT; rep++) {
        rh = ht_search(&t, key, &hp);
        sink += rh->id;
    }
    t1 = now_ns();
    hash_ns = t1 - t0;

    t0 = now_ns();
    for (rep = 0; rep < SEARCH_REPEAT; rep++) {
        rb = binary_search_id(sorted, n, key, &bc);
        sink += rb->id;
    }
    t1 = now_ns();
    bin_ns = t1 - t0;

    printf("\nSearches : %d\n\n", SEARCH_REPEAT);
    printf("%-16s %16s %18s\n", "Method", "Total Time", "Average Time");
    printf("----------------------------------------------------\n");
    printf("%-16s %13.3f ms %15.2f ns\n", "Hash Search", hash_ns / 1e6, hash_ns / SEARCH_REPEAT);
    printf("%-16s %13.3f ms %15.2f ns\n", "Binary Search", bin_ns / 1e6, bin_ns / SEARCH_REPEAT);

    t0 = now_ns();
    for (i = 0; i < n; i++) {
        for (rep = 0; rep < per_key; rep++) {
            rh = ht_search(&t, arr[i].id, &hp);
            sink += rh->id;
        }
        hp_sum += hp;
    }
    t1 = now_ns();
    hash_all_ns = t1 - t0;

    t0 = now_ns();
    for (i = 0; i < n; i++) {
        for (rep = 0; rep < per_key; rep++) {
            rb = binary_search_id(sorted, n, arr[i].id, &bc);
            sink += rb->id;
        }
        bc_sum += bc;
    }
    t1 = now_ns();
    bin_all_ns = t1 - t0;

    printf("\n[Experiment 3 - 참고] 100명 전원의 학번을 각각 %d번씩 검색 (총 %d회)\n\n",
        per_key, per_key * n);
    printf("%-16s %16s %18s %14s\n", "Method", "Total Time", "Average Time", "Avg.Checks");
    printf("-------------------------------------------------------------------\n");
    printf("%-16s %13.3f ms %15.2f ns %14.2f\n", "Hash Search",
        hash_all_ns / 1e6, hash_all_ns / (per_key * n), (double)hp_sum / n);
    printf("%-16s %13.3f ms %15.2f ns %14.2f\n", "Binary Search",
        bin_all_ns / 1e6, bin_all_ns / (per_key * n), (double)bc_sum / n);
    printf("(Avg.Checks: 해시는 확인한 슬롯 수, 이진 탐색은 키 비교 횟수의 평균)\n");

    free(sorted);
    ht_free(&t);
    return 0;
}