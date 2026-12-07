#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "A17_Student.h"
#include "A17_Search.h"
#include "A17_Experiment.h"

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

static int cmp_by_total(const void* a, const void* b)
{
    const Student* x = (const Student*)a, * y = (const Student*)b;
    if (x->total != y->total) return (x->total > y->total) - (x->total < y->total);
    return (x->id > y->id) - (x->id < y->id);
}

int main(int argc, char* argv[])
{
    StudentList list;
    KeyList keys;
    const char* csv_path = DEFAULT_CSV[0];
    int i;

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
    qsort(list.data, (size_t)list.size, sizeof(Student), cmp_by_total);
    printf("학생 %d명의 데이터를 읽고 총점 기준으로 정렬했습니다.\n", list.size);

    print_distribution(list.data, list.size);

    if (build_keys(list.data, list.size, &keys) != 0) {
        fprintf(stderr, "메모리 할당 실패\n");
        free_students(&list);
        return 1;
    }

    run_experiment1(list.data, list.size, &keys);

    run_experiment2(list.data, list.size, &keys);

    free_keys(&keys);
    free_students(&list);
#ifdef _WIN32
    system("pause");
#endif
    return 0;
}