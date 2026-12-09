#ifndef A18_STUDENT_H
#define A18_STUDENT_H

#define NAME_LEN 32

typedef struct {
    int  id;
    char name[NAME_LEN];
    char gender;
    int  korean;
    int  english;
    int  math;
    int  total;
} Student;

typedef struct {
    Student* data;
    int      size;
    int      capacity;
} StudentList;

int  load_students(const char* path, StudentList* list);

void free_students(StudentList* list);

void print_student(const Student* s);

#endif