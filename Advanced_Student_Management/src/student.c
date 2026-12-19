
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/student.h"

#define STUDENT_FILE "data/students.txt"

int isDuplicateID(int id)
{
    struct Student s;
    FILE *fp = fopen(STUDENT_FILE, "r");

    if (fp == NULL)
        return 0;

    while (fscanf(fp, "%d,%49[^,],%d,%49[^,],%59[^,],%14[^\n]",
                  &s.id, s.name, &s.age, s.course, s.email, s.phone) == 6)
    {
        if (s.id == id)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int studentExists(int id)
{
    return isDuplicateID(id);
}

void addStudent(void)
{
    struct Student s;
    FILE *fp;

    printf("\n========== ADD STUDENT ==========\n");

    printf("Enter Student ID: ");
    if (scanf("%d", &s.id) != 1)
    {
        printf("Invalid ID!\n");
        return;
    }

    if (isDuplicateID(s.id))
    {
        printf("Student ID already exists!\n");
        return;
    }

    printf("Enter Student Name: ");
    scanf(" %49[^\n]", s.name);

    printf("Enter Age: ");
    if (scanf("%d", &s.age) != 1 || s.age <= 0)
    {
        printf("Invalid age!\n");
        return;
    }

    printf("Enter Course: ");
    scanf(" %49[^\n]", s.course);

    printf("Enter Email: ");
    scanf("%59s", s.email);

    printf("Enter Phone Number: ");
    scanf("%14s", s.phone);

    fp = fopen(STUDENT_FILE, "a");

    if (fp == NULL)
    {
        printf("Error opening student file!\n");
        return;
    }

    fprintf(fp, "%d,%s,%d,%s,%s,%s\n",
            s.id, s.name, s.age, s.course, s.email, s.phone);

    fclose(fp);
    printf("\nStudent added successfully!\n");
}

void viewStudents(void)
{
    struct Student s;
    FILE *fp = fopen("data/students.txt", "r");

    if (fp == NULL)
    {
        printf("\nError: Cannot open student file!\n");
        return;
    }

    printf("\n========== STUDENT RECORDS ==========\n");

    int found = 0;

    while (fscanf(fp, "%d,%49[^,],%d,%49[^,],%59[^,],%14[^\n]",
                  &s.id, s.name, &s.age,
                  s.course, s.email, s.phone) == 6)
    {
        found = 1;

        printf("\nID: %d\n", s.id);
        printf("Name: %s\n", s.name);
        printf("Age: %d\n", s.age);
        printf("Course: %s\n", s.course);
        printf("Email: %s\n", s.email);
        printf("Phone: %s\n", s.phone);
    }

    if (!found)
    {
        printf("\nNo student records found!\n");
    }

    fclose(fp);
}
void searchStudent(void)
{
    struct Student s;
    int searchID, found = 0;

    FILE *fp = fopen(STUDENT_FILE, "r");

    if (fp == NULL)
    {
        printf("\nNo student records found!\n");
        return;
    }

    printf("\n========== SEARCH STUDENT ==========\n");
    printf("Enter Student ID to Search: ");

    if (scanf("%d", &searchID) != 1)
    {
        printf("Invalid Student ID!\n");
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%d,%49[^,],%d,%49[^,],%59[^,],%14[^\n]",
                  &s.id, s.name, &s.age, s.course, s.email, s.phone) == 6)
    {
        if (s.id == searchID)
        {
            printf("\nStudent Found!\n");
            printf("Student ID : %d\n", s.id);
            printf("Name       : %s\n", s.name);
            printf("Age        : %d\n", s.age);
            printf("Course     : %s\n", s.course);
            printf("Email      : %s\n", s.email);
            printf("Phone      : %s\n", s.phone);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nStudent ID %d not found!\n", searchID);

    fclose(fp);
}


void updateStudent(void)
{
    struct Student s;
    int updateID, found = 0;
    int ch;

    FILE *fp = fopen(STUDENT_FILE, "r");

    if (fp == NULL)
    {
        printf("\nNo student records found!\n");
        return;
    }

    FILE *temp = fopen("data/temp.txt", "w");

    if (temp == NULL)
    {
        fclose(fp);
        printf("Error creating temporary file!\n");
        return;
    }

    printf("\nEnter Student ID to Update: ");

    if (scanf("%d", &updateID) != 1)
    {
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        fclose(fp);
        fclose(temp);
        remove("data/temp.txt");
        printf("Invalid Student ID!\n");
        return;
    }

    while (fscanf(fp, "%d,%49[^,],%d,%49[^,],%59[^,],%14[^\n]",
                  &s.id, s.name, &s.age, s.course, s.email, s.phone) == 6)
    {
        if (s.id == updateID)
        {
            found = 1;

            printf("Enter New Name: ");
            scanf(" %49[^\n]", s.name);

            printf("Enter New Age: ");
            if (scanf("%d", &s.age) != 1 || s.age <= 0)
            {
                while ((ch = getchar()) != '\n' && ch != EOF) {}
                fclose(fp);
                fclose(temp);
                remove("data/temp.txt");
                printf("Invalid age!\n");
                return;
            }

            printf("Enter New Course: ");
            scanf(" %49[^\n]", s.course);

            printf("Enter New Email: ");
            scanf("%59s", s.email);

            printf("Enter New Phone: ");
            scanf("%14s", s.phone);

            /* Clear leftover input */
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        }

        fprintf(temp, "%d,%s,%d,%s,%s,%s\n",
                s.id, s.name, s.age, s.course, s.email, s.phone);
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        if (rename("data/temp.txt", STUDENT_FILE) == 0)
            printf("\nStudent updated successfully!\n");
        else
            printf("\nError replacing student file!\n");
    }
    else
    {
        remove("data/temp.txt");
        printf("\nStudent ID not found!\n");
    }
}

void deleteStudent(void)
{
    struct Student s;
    int deleteID, found = 0;

    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *temp;

    if (fp == NULL)
    {
        printf("\nNo student records found!\n");
        return;
    }

    temp = fopen("data/temp.txt", "w");

    if (temp == NULL)
    {
        fclose(fp);
        printf("Error creating temporary file!\n");
        return;
    }

    printf("Enter Student ID to Delete: ");

    if (scanf("%d", &deleteID) != 1)
    {
        fclose(fp);
        fclose(temp);
        remove("data/temp.txt");
        printf("Invalid Student ID!\n");
        return;
    }

    while (fscanf(fp, "%d,%49[^,],%d,%49[^,],%59[^,],%14[^\n]",
                  &s.id, s.name, &s.age, s.course, s.email, s.phone) == 6)
    {
        if (s.id == deleteID)
        {
            found = 1;
            continue;
        }

        fprintf(temp, "%d,%s,%d,%s,%s,%s\n",
                s.id, s.name, s.age, s.course, s.email, s.phone);
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        if (rename("data/temp.txt", STUDENT_FILE) == 0)
            printf("Student deleted successfully!\n");
        else
            printf("Error replacing student file!\n");
    }
    else
    {
        remove("data/temp.txt");
        printf("Student ID not found!\n");
    }
}
