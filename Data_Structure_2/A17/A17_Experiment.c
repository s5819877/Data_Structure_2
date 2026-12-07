#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "A17_Experiment.h"
#include "A17_Search.h"
#include "A17_Timer.h"

static const int M_LIST[] = {
    5, 10, 20, 30, 50, 70, 100, 120, 150, 180, 200, 250, 300, 500, 1000, 2000
};
#define M_COUNT ((int)(sizeof(M_LIST) / sizeof(M_LIST[0])))

static volatile long long sink;

static int count_total(const Student* sorted, int n, int key)
{
    SearchResult r;
    binary_search_total(sorted, n, key, &r);
    return (r.first < 0) ? 0 : r.last - r.first + 1;
}

int build_keys(const Student* sorted, int n, KeyList* keys)
{
    int cap = (SCORE_MAX - SCORE_MIN + 1) + (SUCCESS_END - SUCCESS_START) / SUCCESS_STEP + 1;
    int v;

    keys->key = malloc(sizeof(int) * (size_t)cap);
    keys->exists = malloc(sizeof(int) * (size_t)cap);
    keys->count = keys->success_count = 0;
    if (keys->key == NULL || keys->exists == NULL) return -1;

    for (v = SUCCESS_START; v <= SUCCESS_END; v += SUCCESS_STEP) {
        if (count_total(sorted, n, v) > 0) {
            keys->key[keys->count] = v;
            keys->exists[keys->count] = 1;
            keys->count++;
            keys->success_count++;
        }
    }
    for (v = SCORE_MIN; v <= SCORE_MAX; v++) {
        if (count_total(sorted, n, v) == 0) {
            keys->key[keys->count] = v;
            keys->exists[keys->count] = 0;
            keys->count++;
        }
    }
    return 0;
}

void free_keys(KeyList* keys)
{
    free(keys->key);
    free(keys->exists);
    keys->key = keys->exists = NULL;
    keys->count = keys->success_count = 0;
}

void print_distribution(const Student* sorted, int n)
{
    int lo, i = 0, max_dup = 0, max_dup_total = 0, distinct = 0;

    while (i < n) {
        int j = i;
        while (j < n && sorted[j].total == sorted[i].total) j++;
        distinct++;
        if (j - i > max_dup) { max_dup = j - i; max_dup_total = sorted[i].total; }
        i = j;
    }

    printf("\n[Total Score Distribution]\n");
    printf("학생 수 %d명, 총점 범위 %d ~ %d, 서로 다른 총점 %d개\n",
        n, sorted[0].total, sorted[n - 1].total, distinct);
    printf("가장 많이 중복된 총점: %d점 (%d명)\n", max_dup_total, max_dup);
    printf("Range        Students\n");
    i = 0;
    for (lo = SCORE_MIN; lo <= SCORE_MAX; lo += 30) {
        int hi = lo + 29, cnt = 0;
        if (hi > SCORE_MAX) hi = SCORE_MAX;
        while (i < n && sorted[i].total <= hi) { cnt++; i++; }
        printf("%3d ~ %3d   %6d  ", lo, hi, cnt);
        { int s; for (s = 0; s < cnt / 200; s++) putchar('#'); }
        putchar('\n');
    }
}

typedef struct {
    double cmp_search, cmp_dup, probes, time_ns;
    int    keys;
} Acc;

typedef void (*SearchFn)(const Student*, int, int, SearchResult*);

static void measure_key(SearchFn fn, const Student* arr, int n, int key,
    Acc* acc, SearchResult* last)
{
    SearchResult r;
    double t0, t1;
    long long cs = 0, cd = 0, pr = 0;
    int rep;

    t0 = now_ns();
    for (rep = 0; rep < REPEAT; rep++) {
        fn(arr, n, key, &r);
        cs += r.cmp_search;
        cd += r.cmp_dup;
        pr += r.probes;
        sink += r.first;
    }
    t1 = now_ns();

    acc->cmp_search += (double)cs / REPEAT;
    acc->cmp_dup += (double)cd / REPEAT;
    acc->probes += (double)pr / REPEAT;
    acc->time_ns += (t1 - t0) / REPEAT;
    acc->keys++;
    *last = r;
}

static void print_acc_row(const char* name, const Acc* a)
{
    if (a->keys == 0) return;
    printf("%-22s %10.2f   (%6.2f + %6.2f) %10.2f %12.1f\n", name,
        (a->cmp_search + a->cmp_dup) / a->keys,
        a->cmp_search / a->keys, a->cmp_dup / a->keys,
        a->probes / a->keys, a->time_ns / a->keys);
}

static void print_acc_header(const char* title)
{
    printf("\n%s\n", title);
    printf("%-22s %10s   %-17s %10s %12s\n", "Method", "Avg.Comparisons",
        "(Search + Dup)", "Avg.Probes", "Avg.Time(ns)");
    printf("--------------------------------------------------------------------------------\n");
}

void run_experiment1(const Student* sorted, int n, const KeyList* keys)
{
    Acc bin_all = { 0 }, ip_all = { 0 }, bin_ok = { 0 }, ip_ok = { 0 }, bin_ng = { 0 }, ip_ng = { 0 };
    SearchResult rb, ri;
    int k;

    for (k = 0; k < keys->count; k++) {
        binary_search_total(sorted, n, keys->key[k], &rb);
        interpolation_search_total(sorted, n, keys->key[k], &ri);
    }

    printf("\n[Experiment 1 - Detail]  (키별 1회 검색 기준)\n");
    printf("%5s %6s %6s | %-24s | %-24s\n", "Key", "Found", "Count",
        "Binary (search/dup/prb)", "Interp (search/dup/prb)");
    printf("------------------------------------------------------------------------\n");

    for (k = 0; k < keys->count; k++) {
        int key = keys->key[k];
        Acc tb = { 0 }, ti = { 0 };

        measure_key(binary_search_total, sorted, n, key, &tb, &rb);
        measure_key(interpolation_search_total, sorted, n, key, &ti, &ri);

        if (rb.first != ri.first || rb.last != ri.last) {
            fprintf(stderr, "결과 불일치: key=%d\n", key);
        }

        printf("%5d %6s %6d | %7lld %6lld %6d     | %7lld %6lld %6d\n",
            key, rb.first >= 0 ? "Yes" : "No",
            rb.first >= 0 ? rb.last - rb.first + 1 : 0,
            rb.cmp_search, rb.cmp_dup, rb.probes,
            ri.cmp_search, ri.cmp_dup, ri.probes);

#define ADD(dst, src) do { (dst).cmp_search += (src).cmp_search; \
            (dst).cmp_dup += (src).cmp_dup; (dst).probes += (src).probes; \
            (dst).time_ns += (src).time_ns; (dst).keys += (src).keys; } while (0)
        ADD(bin_all, tb); ADD(ip_all, ti);
        if (keys->exists[k]) { ADD(bin_ok, tb); ADD(ip_ok, ti); }
        else { ADD(bin_ng, tb); ADD(ip_ng, ti); }
#undef ADD
    }

    printf("\n[Experiment 1]\n");
    printf("검색 키 %d개 (성공 %d개, 실패 %d개), 키마다 %d회 반복 검색 후 평균\n",
        keys->count, keys->success_count, keys->count - keys->success_count, REPEAT);
    print_acc_header("All keys");
    print_acc_row("Binary Search", &bin_all);
    print_acc_row("Interpolation Search", &ip_all);
    print_acc_header("Successful searches");
    print_acc_row("Binary Search", &bin_ok);
    print_acc_row("Interpolation Search", &ip_ok);
    print_acc_header("Failed searches");
    print_acc_row("Binary Search", &bin_ng);
    print_acc_row("Interpolation Search", &ip_ng);
}

static double avg_index_comparisons(const Student* sorted, int n, int m, const KeyList* keys)
{
    IndexTable t;
    IndexResult r;
    long long sum = 0;
    int k;

    if (build_index(sorted, n, m, &t) != 0) return -1.0;
    for (k = 0; k < keys->count; k++) {
        indexed_search(sorted, n, &t, keys->key[k], &r);
        sum += r.cmp_index + r.cmp_block;
    }
    free_index(&t);
    return (double)sum / keys->count;
}

int run_experiment2(const Student* sorted, int n, const KeyList* keys)
{
    int best_cmp_m = 0, best_time_m = 0, sweep_best_m = 1;
    double best_cmp = 1e300, best_time = 1e300, sweep_best = 1e300;
    int i, k, m;

    printf("\n[Experiment 2]\n");
    printf("검색 키 %d개 (실험 1과 동일), 키마다 %d회 반복 검색 후 평균\n", keys->count, REPEAT);
    printf("%-15s %8s %16s %9s %9s %13s %14s\n", "Index Size (m)", "Block",
        "Avg.Comparisons", "(Index", "+ Block)", "Avg.Time(ns)", "Build Time(ns)");
    printf("-------------------------------------------------------------------------------------\n");

    for (i = 0; i < M_COUNT; i++) {
        IndexTable t;
        IndexResult r;
        SearchResult rb;
        double t0, t1, build_ns, search_ns = 0, ci = 0, cb = 0;
        int rep;

        m = M_LIST[i];
        if (m > n) break;

        t0 = now_ns();
        for (rep = 0; rep < BUILD_REPEAT; rep++) {
            if (build_index(sorted, n, m, &t) != 0) return -1;
            sink += t.entry[t.m - 1].max_total;
            free_index(&t);
        }
        t1 = now_ns();
        build_ns = (t1 - t0) / BUILD_REPEAT;

        if (build_index(sorted, n, m, &t) != 0) return -1;

        for (k = 0; k < keys->count; k++) {
            int key = keys->key[k];
            long long si = 0, sb = 0;

            indexed_search(sorted, n, &t, key, &r);
            binary_search_total(sorted, n, key, &rb);
            if (r.first != rb.first || r.last != rb.last)
                fprintf(stderr, "결과 불일치: m=%d key=%d\n", m, key);

            t0 = now_ns();
            for (rep = 0; rep < REPEAT; rep++) {
                indexed_search(sorted, n, &t, key, &r);
                si += r.cmp_index;
                sb += r.cmp_block;
                sink += r.first;
            }
            t1 = now_ns();

            ci += (double)si / REPEAT;
            cb += (double)sb / REPEAT;
            search_ns += (t1 - t0) / REPEAT;
        }
        free_index(&t);

        ci /= keys->count;
        cb /= keys->count;
        search_ns /= keys->count;

        printf("%-15d %8d %16.2f %9.2f %9.2f %13.1f %14.1f\n",
            m, n / m, ci + cb, ci, cb, search_ns, build_ns);

        if (ci + cb < best_cmp) { best_cmp = ci + cb;    best_cmp_m = m; }
        if (search_ns < best_time) { best_time = search_ns; best_time_m = m; }
    }

    for (m = 1; m <= SWEEP_MAX_M && m <= n; m++) {
        double c = avg_index_comparisons(sorted, n, m, keys);
        if (c >= 0 && c < sweep_best) { sweep_best = c; sweep_best_m = m; }
    }

    printf("-------------------------------------------------------------------------------------\n");
    printf("Best Index Size : %d  (표의 m 중 평균 비교 횟수 최소: %.2f회)\n", best_cmp_m, best_cmp);
    printf("Best Index Size (time) : %d  (표의 m 중 평균 실행시간 최소: %.1f ns)\n",
        best_time_m, best_time);
    printf("m = 1 ~ %d 전체 탐색 시 평균 비교 횟수 최소: m = %d (%.2f회)\n",
        SWEEP_MAX_M, sweep_best_m, sweep_best);
    return 0;
}