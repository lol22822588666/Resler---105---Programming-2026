#include <app.h>

#define name_len 50

typedef struct Student
{
    char  name[name_len];
    int   birth_year;
    int   course;
    float avg_score;
} student, * pstudent;

int read_int(const char* msg, int min, int max)
{
    int value;
    while (1)
    {
        printf("%s", msg);
        if (scanf("%d", &value) == 1 && value >= min && value <= max)
        {
            return value;
        }
        printf("  Invalid input (allowed range: %d to %d). Try again.\n", min, max);
        while (getchar() != '\n');
    }
}


float read_float(const char* msg, float min, float max)
{
    float value;
    while (1)
    {
        printf("%s", msg);
        if (scanf("%f", &value) == 1 && value >= min && value <= max)
        {
            return value;
        }
        printf("  Invalid input (allowed range: %.0f to %.0f). Try again.\n", min, max);
        while (getchar() != '\n');
    }
}

void input_student(pstudent s, int number)
{
    printf("\nStudent #%d\n", number);
    printf("  Name: ");
    scanf(" %49[^\n]", s->name);
    s->birth_year = read_int("  Birth year: ", 1950, 2015);
    s->course = read_int("  Course (1-6): ", 1, 6);
    s->avg_score = read_float("  Average session score (0-100): ", 0.0f, 100.0f);
}

int cmp_asc(const void* a, const void* b)
{
    const pstudent s1 = (const pstudent)a;
    const pstudent s2 = (const pstudent)b;

    if (s1->avg_score < s2->avg_score) return -1;
    if (s1->avg_score > s2->avg_score) return 1;
    return strcmp(s1->name, s2->name);
}

int cmp_desc(const void* a, const void* b)
{
    const pstudent s1 = (const pstudent)a;
    const pstudent s2 = (const pstudent)b;

    if (s1->avg_score > s2->avg_score) return -1;
    if (s1->avg_score < s2->avg_score) return 1;
    return strcmp(s1->name, s2->name);
}

void print_list(const pstudent list, int n, const char* title)
{
    int i;
    printf("\n=== %s ===\n", title);
    printf("%-4s %-25s %-11s %-7s %-9s\n", "No", "Name", "Birth year", "Course", "Avg score");
    printf("-------------------------------------------------------------\n");
    for (i = 0; i < n; ++i)
    {
        printf("%-4d %-25s %-11d %-7d %-9.2f\n",
            i + 1, list[i].name, list[i].birth_year,
            list[i].course, list[i].avg_score);
    }
}

int main()
{
    int n = read_int("Number of students in the group: ", 1, 100);
    int i;

    pstudent students = (pstudent)malloc(n * sizeof(student));
    if (!students)
    {
        printf("Not enough memory\n");
        return -1;
    }

    for (i = 0; i < n; ++i)
    {
        input_student(&students[i], i + 1);
    }

    print_list(students, n, "Original list");

    qsort(students, n, sizeof(student), cmp_asc);
    print_list(students, n, "Sorted by average score: ASCENDING");

    qsort(students, n, sizeof(student), cmp_desc);
    print_list(students, n, "Sorted by average score: DESCENDING");

    free(students);
    return 0;
}
