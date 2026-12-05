#include <stdio.h>
#include <string.h>
#include "student.h"

float compute_average(const Student *s)
{
    float sum = 0.0f;

    for (int i = 0; i < NUM_GRADES; i++)
        sum += s->grades[i];

    return sum / NUM_GRADES;
}

float read_grade(int number)
{
    float grade;

    while (1) {
        printf("Grade %d: ", number);
        scanf("%f", &grade);

        if (grade >= 0.0f && grade <= 100.0f)
            return grade;

        printf("Grade must be between 0 and 100.\n");
    }
}

Student *find_student(Student *list, int count, int id)
{
    for (int i = 0; i < count; i++) {
        if (list[i].id == id)
            return &list[i];
    }

    return NULL;
}

void add_student(Student *list, int *count)
{
    int id;

    if (*count == MAX_STUDENTS) {
        printf("List is full!\n");
        return;
    }

    printf("ID: ");
    scanf("%d", &id);

    if (find_student(list, *count, id) != NULL) {
        printf("ID already exists!\n");
        return;
    }

    list[*count].id = id;

    printf("Name: ");
    scanf(" %49[^\n]", list[*count].name);

    for (int i = 0; i < NUM_GRADES; i++)
        list[*count].grades[i] = read_grade(i + 1);

    list[*count].average = compute_average(&list[*count]);

    (*count)++;

    printf("Student added.\n");
}

void print_student(const Student *s)
{
    printf("%-7d %-24s %6.1f %9.1f %7.1f   avg: %.2f\n",
           s->id,
           s->name,
           s->grades[0],
           s->grades[1],
           s->grades[2],
           s->average);
}

void print_all(const Student *list, int count)
{
    if (count == 0) {
        printf("No students yet.\n");
        return;
    }

    for (const Student *p = list; p < list + count; p++)
        print_student(p);
}

void swap_students(Student *a, Student *b)
{
    Student temp = *a;
    *a = *b;
    *b = temp;
}

void sort_by_average(Student *list, int count)
{
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (list[j].average < list[j + 1].average)
                swap_students(&list[j], &list[j + 1]);
        }
    }
}

void update_grades(Student *s)
{
    for (int i = 0; i < NUM_GRADES; i++)
        s->grades[i] = read_grade(i + 1);

    s->average = compute_average(s);

    printf("Grades updated.\n");
}

int delete_student(Student *list, int *count, int id)
{
    Student *student = find_student(list, *count, id);

    if (student == NULL)
        return 0;

    int index = (int)(student - list);

    for (int i = index; i < *count - 1; i++)
        list[i] = list[i + 1];

    (*count)--;

    return 1;
}

void print_stats(const Student *list, int count)
{
    if (count == 0) {
        printf("No students yet.\n");
        return;
    }

    const Student *highest = &list[0];
    const Student *lowest = &list[0];

    float total = 0.0f;

    for (int i = 0; i < count; i++) {
        if (list[i].average > highest->average)
            highest = &list[i];

        if (list[i].average < lowest->average)
            lowest = &list[i];

        total += list[i].average;
    }

    printf("Highest average: %.2f (%s)\n",
           highest->average,
           highest->name);

    printf("Lowest average:      %.2f (%s)\n",
           lowest->average,
           lowest->name);

    printf("Class average:       %.2f\n",
           total / count);
}
