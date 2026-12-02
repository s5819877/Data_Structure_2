#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "A16_Student.h"
#include "A16_Search.h"
#include "A16_Experiment.h"

#ifdef _WIN32
#include <direct.h>
#define GETCWD _getcwd
#else
#include <unistd.h>
#define GETCWD getcwd
#endif

static const char* DEFAULT_CSV[] = {
    "dataset_id_ascending (1).csv",
    "dataset_id_ascending(1).csv",
    "dataset_id_ascending_1.csv",
    "dataset_id_ascending.csv"
};
#define DEFAULT_CSV_COUNT ((int)(sizeof(DEFAULT_CSV) / sizeof(DEFAULT_CSV[0])))

static int file_exists(const char* path)
{
    FILE* fp = fopen(path, "r");
    if (fp == NULL) return 0;
    fclose(fp);
    return 1;
}

static int cmp_int(const void* a, const void* b)
{
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

static void search_and_print(const Student* original, const Student* sorted, int n,
    const char* key, int* seq_idx, int* bin_idx)
{
    long long seq_cmp = 0, bin_cmp = 0;
    int sc = sequential_search(original, n, key, seq_idx, n, &seq_cmp);
    int bc = binary_search(sorted, n, key, bin_idx, n, &bin_cmp);
    int i, match = (sc == bc);

    if (match) {
        int* a = malloc(sizeof(int) * (size_t)(sc + 1));
        int* b = malloc(sizeof(int) * (size_t)(sc + 1));
        for (i = 0; i < sc; i++) { a[i] = original[seq_idx[i]].id; b[i] = sorted[bin_idx[i]].id; }
        qsort(a, (size_t)sc, sizeof(int), cmp_int);
        qsort(b, (size_t)sc, sizeof(int), cmp_int);
        match = (memcmp(a, b, sizeof(int) * (size_t)sc) == 0);
        free(a); free(b);
    }

    printf("\nSearch Result : \"%s\"\n", key);
    printf("======================================\n");
    if (sc == 0) {
        printf("일치하는 학생이 없습니다.\n");
    }
    else {
        if (sc > 1) printf("동명이인 %d명\n", sc);
        for (i = 0; i < sc; i++) {
            if (i > 0) printf("--------------------------------------\n");
            print_student(&original[seq_idx[i]]);
        }
    }
    printf("======================================\n");
    printf("비교 횟수 - Sequential: %lld, Binary: %lld (정렬 비용 제외)\n",
        seq_cmp, bin_cmp);
    printf("두 방법의 검색 결과: %s\n", match ? "일치" : "불일치");
}

int main(int argc, char* argv[])
{
    StudentList list;
    Student* sorted;
    QueryList queries;
    long long sort_cmp = 0;
    int* seq_idx, * bin_idx;
    int n, i;

    const char* csv_path = DEFAULT_CSV[0];

    if (argc >= 2) {
        csv_path = argv[1];
    }
    else {
        for (i = 0; i < DEFAULT_CSV_COUNT; i++) {
            if (file_exists(DEFAULT_CSV[i])) { csv_path = DEFAULT_CSV[i]; break; }
        }
    }

    if (load_students(csv_path, &list) != 0) {
        char cwd[1024];
        if (GETCWD(cwd, sizeof(cwd)) != NULL)
            fprintf(stderr, "현재 실행 폴더: %s\n", cwd);
        fprintf(stderr, "위 폴더에 CSV 파일이 있는지 확인하세요. 찾는 이름:\n");
        for (i = 0; i < DEFAULT_CSV_COUNT; i++)
            fprintf(stderr, "  %s\n", DEFAULT_CSV[i]);
#ifdef _WIN32
        system("pause");
#endif
        return 1;
    }
    n = list.size;
    if (n == 0) {
        fprintf(stderr, "학생 데이터가 없습니다.\n");
        free_students(&list);
        return 1;
    }
    printf("학생 %d명의 데이터를 읽었습니다.\n", n);

    sorted = malloc(sizeof(Student) * (size_t)n);
    seq_idx = malloc(sizeof(int) * (size_t)n);
    bin_idx = malloc(sizeof(int) * (size_t)n);
    if (!sorted || !seq_idx || !bin_idx) {
        fprintf(stderr, "메모리 할당 실패\n");
        return 1;
    }
    memcpy(sorted, list.data, sizeof(Student) * (size_t)n);
    quick_sort(sorted, n, &sort_cmp);
    printf("퀵 정렬 완료: 이름 비교 %lld회\n", sort_cmp);

    if (argc > 2) {
        for (i = 2; i < argc; i++)
            search_and_print(list.data, sorted, n, argv[i], seq_idx, bin_idx);
    }
    else {
        char buf[128];
        for (;;) {
            printf("\n검색할 이름 (빈 줄 입력 시 실험 시작): ");
            fflush(stdout);
            if (fgets(buf, sizeof(buf), stdin) == NULL) break;
            buf[strcspn(buf, "\r\n")] = '\0';
            if (buf[0] == '\0') break;
            search_and_print(list.data, sorted, n, buf, seq_idx, bin_idx);
        }
    }

    if (build_queries(&list, EXP_K_MAX, &queries) != 0) {
        fprintf(stderr, "메모리 할당 실패\n");
        return 1;
    }
    run_experiment(list.data, sorted, n, sort_cmp, &queries);

    free_queries(&queries);
    free(seq_idx);
    free(bin_idx);
    free(sorted);
    free_students(&list);
    return 0;
}