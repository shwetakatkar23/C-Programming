#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include "../include/student.h"
#include "../include/search.h"

#define STUDENT_FILE "data/students.txt"

// Check whether a name contains the search text (case-insensitive)
static int containsIgnoreCase(const char *text, const char *pattern)
{
    int i, j;

    for (i = 0; text[i] != '\0'; i++)
    {
        for (j = 0; pattern[j] != '\0'; j++)
        {
            if (text[i + j] == '\0' ||
                tolower((unsigned char)text[i + j]) !=
                tolower((unsigned char)pattern[j]))
            {
                break;
            }
        }

        if (pattern[j] == '\0')
            return 1;
    }

    return 0;
}
void searchByName(void)
{
    struct Student s;
    char searchName[50];
    int found = 0;

    FILE *fp = fopen(STUDENT_FILE, "r");

    if (fp == NULL)
    {
        printf("\nNo student records found!\n");
        return;
    }

    printf("\n========== SEARCH STUDENT BY NAME ==========\n");
    printf("Enter student name: ");

    if (scanf(" %49[^\n]", searchName) != 1)
    {
        printf("\nInvalid name!\n");
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%d,%49[^,],%d,%49[^,],%59[^,],%14[^\n]\n",
                  &s.id, s.name, &s.age, s.course,
                  s.email, s.phone) == 6)
    {
        if (containsIgnoreCase(s.name, searchName))
        {
            found = 1;

            printf("\nStudent Found!\n");
            printf("ID     : %d\n", s.id);
            printf("Name   : %s\n", s.name);
            printf("Age    : %d\n", s.age);
            printf("Course : %s\n", s.course);
            printf("Email  : %s\n", s.email);
            printf("Phone  : %s\n", s.phone);

            printf("-----------------------------------\n");
        }
    }

    if (!found)
    {
        printf("\nNo student found with name: %s\n", searchName);
    }

    fclose(fp);
}

void searchByCourse(void)
{
    struct Student s;
    char searchCourse[50];
    int found = 0;

    FILE *fp = fopen(STUDENT_FILE, "r");

    if (fp == NULL)
    {
        printf("\nNo student records found!\n");
        return;
    }

    printf("\n========== SEARCH STUDENT BY COURSE ==========\n");
    printf("Enter course name: ");

    if (scanf(" %49[^\n]", searchCourse) != 1)
    {
        printf("\nInvalid course name!\n");
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%d,%49[^,],%d,%49[^,],%59[^,],%14[^\n]\n",
                  &s.id, s.name, &s.age, s.course,
                  s.email, s.phone) == 6)
    {
        if (containsIgnoreCase(s.course, searchCourse))
        {
            found = 1;

            printf("\nStudent Found!\n");
            printf("ID     : %d\n", s.id);
            printf("Name   : %s\n", s.name);
            printf("Age    : %d\n", s.age);
            printf("Course : %s\n", s.course);
            printf("Email  : %s\n", s.email);
            printf("Phone  : %s\n", s.phone);

            printf("-----------------------------------\n");
        }
    }

    if (!found)
    {
        printf("\nNo student found in course: %s\n", searchCourse);
    }

    fclose(fp);
}

void sortStudentsByID(void)
{
    struct Student students[1000];
    struct Student temp;

    int count = 0;
    int i, j;

    FILE *fp = fopen(STUDENT_FILE, "r");

    if (fp == NULL)
    {
        printf("\nNo student records found!\n");
        return;
    }

    // Read student records into an array
    while (count < 1000 &&
           fscanf(fp, "%d,%49[^,],%d,%49[^,],%59[^,],%14[^\n]\n",
                  &students[count].id,
                  students[count].name,
                  &students[count].age,
                  students[count].course,
                  students[count].email,
                  students[count].phone) == 6)
    {
        count++;
    }

    fclose(fp);

    if (count == 0)
    {
        printf("\nNo student records available!\n");
        return;
    }

    // Bubble Sort by student ID
    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            if (students[j].id > students[j + 1].id)
            {
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    // Display sorted records
    printf("\n========== STUDENTS SORTED BY ID ==========\n");

    for (i = 0; i < count; i++)
    {
        printf("\nID     : %d\n", students[i].id);
        printf("Name   : %s\n", students[i].name);
        printf("Age    : %d\n", students[i].age);
        printf("Course : %s\n", students[i].course);
        printf("Email  : %s\n", students[i].email);
        printf("Phone  : %s\n", students[i].phone);

        printf("-----------------------------------\n");
    }
}
void sortStudentsByName(void)
{
    struct Student students[1000];
    struct Student temp;

    int count = 0;
    int i, j;

    FILE *fp = fopen(STUDENT_FILE, "r");

    if (fp == NULL)
    {
        printf("\nNo student records found!\n");
        return;
    }

    // Read student records into an array
    while (count < 1000 &&
           fscanf(fp, "%d,%49[^,],%d,%49[^,],%59[^,],%14[^\n]\n",
                  &students[count].id,
                  students[count].name,
                  &students[count].age,
                  students[count].course,
                  students[count].email,
                  students[count].phone) == 6)
    {
        count++;
    }

    fclose(fp);

    if (count == 0)
    {
        printf("\nNo student records available!\n");
        return;
    }

    // Bubble Sort alphabetically by name
    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            if (strcasecmp(students[j].name, students[j + 1].name) > 0)
            {
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    // Display sorted records
    printf("\n========== STUDENTS SORTED BY NAME ==========\n");

    for (i = 0; i < count; i++)
    {
        printf("\nID     : %d\n", students[i].id);
        printf("Name   : %s\n", students[i].name);
        printf("Age    : %d\n", students[i].age);
        printf("Course : %s\n", students[i].course);
        printf("Email  : %s\n", students[i].email);
        printf("Phone  : %s\n", students[i].phone);

        printf("-----------------------------------\n");
    }
}