#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "A18_Student.h"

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

static char* trim_field(char* f)
{
    char* e;
    while (*f == ' ' || *f == '"') f++;
    e = f + strlen(f);
    while (e > f && (e[-1] == ' ' || e[-1] == '"')) e--;
    *e = '\0';
    return f;
}

static int parse_line(char* line, Student* s)
{
    char* field[6];
    int count = 0;
    char* p = line;

    while (count < 6) {
        field[count++] = p;
        p += strcspn(p, ",;\t");
        if (*p == '\0') break;
        *p++ = '\0';
    }
    if (count < 6) return 0;

    {
        char* id = trim_field(field[0]);
        char* name = trim_field(field[1]);
        char* gender = trim_field(field[2]);
        char* end;

        s->id = (int)strtol(id, &end, 10);
        if (end == id) return 0;
        if (name[0] == '\0') return 0;

        strncpy(s->name, name, NAME_LEN - 1);
        s->name[NAME_LEN - 1] = '\0';
        s->gender = gender[0];
        s->korean = atoi(trim_field(field[3]));
        s->english = atoi(trim_field(field[4]));
        s->math = atoi(trim_field(field[5]));
    }
    return 1;
}

int load_students(const char* path, StudentList* list)
{
    FILE* fp = fopen(path, "r");
    char line[512];
    int line_no = 0;
    int bad = 0;

    list->data = NULL;
    list->size = 0;
    list->capacity = 0;

    if (fp == NULL) {
        fprintf(stderr, "파일을 열 수 없습니다: %s\n", path);
        return -1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        Student s;
        char* p = line;
        line_no++;

        line[strcspn(line, "\r\n")] = '\0';
        if (line_no == 1 && (unsigned char)p[0] == 0xEF &&
            (unsigned char)p[1] == 0xBB && (unsigned char)p[2] == 0xBF)
            p += 3;
        if (p[0] == '\0') continue;

        if (!parse_line(p, &s)) {
            if (line_no > 1 && ++bad <= 5)
                fprintf(stderr, "형식 오류 (%d행): %.60s\n", line_no, p);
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

    if (bad > 5) fprintf(stderr, "... 형식 오류 총 %d행\n", bad);
    if (list->size == 0) {
        fprintf(stderr, "학생 데이터를 읽지 못했습니다. "
            "파일이 CSV 형식(쉼표로 구분된 텍스트)으로 저장되었는지 확인하세요.\n");
        free_students(list);
        return -1;
    }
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