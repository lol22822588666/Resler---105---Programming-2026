#include "app.h"

typedef struct Student {
    char name[50];
    int birth_year;
    int course;
    double avg_grade;
} STUDENT;

void print_student(const STUDENT* ps) {
    printf("%s; Birth Year: %d; Course: %d; Average Grade: %.2f\n",
        ps->name, ps->birth_year, ps->course, ps->avg_grade);
}

void print_students(STUDENT students[], int size) {
    for (int i = 0; i < size; ++i) {
        print_student(&students[i]);
    }
}

int compare_name_asc(const void* s1, const void* s2) {
    const STUDENT* ps1 = (const STUDENT*)s1;
    const STUDENT* ps2 = (const STUDENT*)s2;
    return _stricmp(ps1->name, ps2->name);
}

int compare_birth_year_asc(const void* s1, const void* s2) {
    const STUDENT* ps1 = (const STUDENT*)s1;
    const STUDENT* ps2 = (const STUDENT*)s2;
    return ps1->birth_year - ps2->birth_year;
}

int compare_course_asc(const void* s1, const void* s2) {
    const STUDENT* ps1 = (const STUDENT*)s1;
    const STUDENT* ps2 = (const STUDENT*)s2;
    return ps1->course - ps2->course;
}

int compare_avg_grade_asc(const void* s1, const void* s2) {
    const STUDENT* ps1 = (const STUDENT*)s1;
    const STUDENT* ps2 = (const STUDENT*)s2;
    if (ps1->avg_grade < ps2->avg_grade) return -1;
    if (ps1->avg_grade > ps2->avg_grade) return 1;
    return 0;
}

int compare_name_desc(const void* s1, const void* s2) {
    return compare_name_asc(s2, s1);
}

int compare_birth_year_desc(const void* s1, const void* s2) {
    return compare_birth_year_asc(s2, s1);
}

int compare_course_desc(const void* s1, const void* s2) {
    return compare_course_asc(s2, s1);
}

int compare_avg_grade_desc(const void* s1, const void* s2) {
    return compare_avg_grade_asc(s2, s1);
}

int main() {
    STUDENT students[] = {
        {"Ignat Dmytrov", 2007, 1, 90},
        {"Leonid Ignatov", 2008, 1, 85},
        {"Maksym Leonidov", 2009, 3, 80},
        {"Yakov Maksymov", 2008, 2, 75},
        {"Dmytro Yakovlev", 2007, 2, 70}
    };

    int sz = sizeof(students) / sizeof(students[0]);

    printf("Name A-Z\n");
    qsort(students, sz, sizeof(STUDENT), compare_name_asc);
    print_students(students, sz);

    printf("\nName Z-A\n");
    qsort(students, sz, sizeof(STUDENT), compare_name_desc);
    print_students(students, sz);

    printf("\nBirth Year Ascending\n");
    qsort(students, sz, sizeof(STUDENT), compare_birth_year_asc);
    print_students(students, sz);

    printf("\nBirth Year Descending\n");
    qsort(students, sz, sizeof(STUDENT), compare_birth_year_desc);
    print_students(students, sz);

    printf("\nCourse Ascending\n");
    qsort(students, sz, sizeof(STUDENT), compare_course_asc);
    print_students(students, sz);

    printf("\nCourse Descending\n");
    qsort(students, sz, sizeof(STUDENT), compare_course_desc);
    print_students(students, sz);

    printf("\nAverage Grade Ascending\n");
    qsort(students, sz, sizeof(STUDENT), compare_avg_grade_asc);
    print_students(students, sz);

    printf("\nAverage Grade Descending\n");
    qsort(students, sz, sizeof(STUDENT), compare_avg_grade_desc);
    print_students(students, sz);

    return 0;
}