#include <stdio.h>
#include "../include/student.h"
#include "../include/marks.h"
#include "../include/report.h"

#define STUDENT_FILE "data/students.txt"

void totalStudents(void)
{
    struct Student s;
    int count = 0;

    FILE *fp = fopen(STUDENT_FILE, "r");

    if (fp == NULL)
    {
        printf("\nNo student records found!\n");
        return;
    }

    // Read each student record
    while (fscanf(fp, "%d,%49[^,],%d,%49[^,],%59[^,],%14[^\n]\n",
                  &s.id,
                  s.name,
                  &s.age,
                  s.course,
                  s.email,
                  s.phone) == 6)
    {
        count++;
    }

    fclose(fp);

    printf("\n========== STUDENT STATISTICS ==========\n");
    printf("Total Registered Students: %d\n", count);
    printf("========================================\n");
}
void calculateClassAverage(void)
{
    struct StudentMarks m;

    float total;
    float percentage;
    float sumPercentage = 0.0f;

    int count = 0;

    FILE *fp = fopen("data/marks.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo marks records found!\n");
        return;
    }

    while (fscanf(fp, "%d,%f,%f,%f,%f,%f",
                  &m.studentID,
                  &m.cProgramming,
                  &m.dataStructures,
                  &m.mathematics,
                  &m.digitalElectronics,
                  &m.computerNetworks) == 6)
    {
        total = m.cProgramming +
                m.dataStructures +
                m.mathematics +
                m.digitalElectronics +
                m.computerNetworks;

        percentage = total / 5.0f;

        sumPercentage += percentage;
        count++;
    }

    fclose(fp);

    if (count == 0)
    {
        printf("\nNo marks records available!\n");
        return;
    }

    printf("\n========== CLASS AVERAGE REPORT ==========\n");

    printf("Students with marks : %d\n", count);

    printf("Class Average       : %.2f%%\n",
           sumPercentage / count);

    printf("==========================================\n");
}
void displayTopper(void)
{
    struct StudentMarks m;

    int topperID = -1;
    float highestPercentage = -1.0f;
    float total;
    float percentage;

    FILE *fp = fopen("data/marks.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo marks records found!\n");
        return;
    }

    while (fscanf(fp, "%d,%f,%f,%f,%f,%f",
                  &m.studentID,
                  &m.cProgramming,
                  &m.dataStructures,
                  &m.mathematics,
                  &m.digitalElectronics,
                  &m.computerNetworks) == 6)
    {
        total = m.cProgramming +
                m.dataStructures +
                m.mathematics +
                m.digitalElectronics +
                m.computerNetworks;

        percentage = total / 5.0f;

        if (percentage > highestPercentage)
        {
            highestPercentage = percentage;
            topperID = m.studentID;
        }
    }

    fclose(fp);

    if (topperID == -1)
    {
        printf("\nNo marks records available!\n");
        return;
    }

    printf("\n========== CLASS TOPPER ==========\n");

    printf("Topper Student ID : %d\n", topperID);
    printf("Total Marks       : %.2f / 500\n",
           highestPercentage * 5.0f);
    printf("Percentage        : %.2f%%\n",
           highestPercentage);

    printf("==================================\n");
}
void displayPassFailStatistics(void)
{
    struct StudentMarks m;

    int totalStudents = 0;
    int passed = 0;
    int failed = 0;

    float passPercentage;

    FILE *fp = fopen("data/marks.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo marks records found!\n");
        return;
    }

    while (fscanf(fp, "%d,%f,%f,%f,%f,%f",
                  &m.studentID,
                  &m.cProgramming,
                  &m.dataStructures,
                  &m.mathematics,
                  &m.digitalElectronics,
                  &m.computerNetworks) == 6)
    {
        totalStudents++;

        if (m.cProgramming >= 35 &&
            m.dataStructures >= 35 &&
            m.mathematics >= 35 &&
            m.digitalElectronics >= 35 &&
            m.computerNetworks >= 35)
        {
            passed++;
        }
        else
        {
            failed++;
        }
    }

    fclose(fp);

    if (totalStudents == 0)
    {
        printf("\nNo marks records available!\n");
        return;
    }

    passPercentage = ((float)passed / totalStudents) * 100.0f;

    printf("\n========== PASS / FAIL STATISTICS ==========\n");

    printf("Total Students : %d\n", totalStudents);
    printf("Passed         : %d\n", passed);
    printf("Failed         : %d\n", failed);

    printf("Pass Percentage: %.2f%%\n", passPercentage);

    printf("============================================\n");
}