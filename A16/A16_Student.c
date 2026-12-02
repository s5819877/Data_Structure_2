#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "A16_Student.h"

static int push_student(StudentList* list, const Student* s)
{
    if (list->size == list->capacity) {
        int new_cap = (list->capacity == 0) ? 1024 : list->capacity * 2;
        Student* p = (Student*)realloc(list->data, sizeof(Student) * new_cap);
        if (p == NULL) return -1;
        list->data = p;
        list->capacity = new_cap;
    }
    list->data[list->size++] = *s;
    return 0;
}

int load_students(const char* path, StudentList* list)
{
    FILE* fp = fopen(path, "r");
    char line[256];
    int line_no = 0;

    list->data = NULL;
    list->size = 0;
    list->capacity = 0;

    if (fp == NULL) {
        fprintf(stderr, "파일을 열 수 없습니다: %s\n", path);
        return -1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        Student s;
        line_no++;

        line[strcspn(line, "\r\n")] = '\0';
        if (line_no == 1) continue;
        if (line[0] == '\0') continue;

        if (sscanf(line, "%d,%31[^,],%c,%d,%d,%d",
            &s.id, s.name, &s.gender,
            &s.korean, &s.english, &s.math) != 6) {
            fprintf(stderr, "형식 오류 (%d행): %s\n", line_no, line);
            continue;
        }
        s.total = s.korean + s.english + s.math;

        if (push_student(list, &s) != 0) {
            fprintf(stderr, "메모리 할당 실패\n");
            fclose(fp);
            free_students(list);
            return -1;
        }
    }

    fclose(fp);
    return 0;
}

void free_students(StudentList* list)
{
    free(list->data);
    list->data = NULL;
    list->size = 0;
    list->capacity = 0;
}

void print_student(const Student* s)
{
    printf("ID      : %d\n", s->id);
    printf("Name    : %s\n", s->name);
    printf("Gender  : %c\n", s->gender);
    printf("Korean  : %d\n", s->korean);
    printf("English : %d\n", s->english);
    printf("Math    : %d\n", s->math);
    printf("Total   : %d\n", s->total);
}