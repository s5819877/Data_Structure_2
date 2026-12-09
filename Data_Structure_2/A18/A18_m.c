#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "A18_Student.h"
#include "A18_Experiment.h"

#ifdef _WIN32
#include <direct.h>
#define GETCWD _getcwd
#else
#include <unistd.h>
#define GETCWD getcwd
#endif

static const char* DEFAULT_CSV[] = {
    "dataset_id_ascending(100 sampled).csv",
    "dataset_id_ascending (100 sampled).csv",
    "dataset_id_ascending100_sampled.csv",
    "dataset_id_ascending100_sampled (1).csv",
    "dataset_id_ascending100_sampled(1).csv",
    "dataset_id_ascending100_sampled_1.csv"
};
#define DEFAULT_CSV_COUNT ((int)(sizeof(DEFAULT_CSV) / sizeof(DEFAULT_CSV[0])))

static int file_exists(const char* path)
{
    FILE* fp = fopen(path, "r");
    if (fp == NULL) return 0;
    fclose(fp);
    return 1;
}

int main(int argc, char* argv[])
{
    StudentList list;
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
    printf("학생 %d명의 데이터를 읽었습니다. (%s)\n", list.size, csv_path);

    run_experiment1(list.data, list.size);
    run_experiment2(list.data, list.size);
    run_experiment3(list.data, list.size);

    free_students(&list);
#ifdef _WIN32
    system("pause");
#endif
    return 0;
}