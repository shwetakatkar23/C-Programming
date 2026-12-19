
#include <stdio.h>
#include "../include/marks.h"
#include "../include/student.h"

#define MARKS_FILE "data/marks.txt"

// Check whether marks already exist for a student
static int marksExists(int id)
{
    struct StudentMarks m;

    FILE *fp = fopen(MARKS_FILE, "r");

    if (fp == NULL)
        return 0;

    while (fscanf(fp, "%d,%f,%f,%f,%f,%f",
                  &m.studentID,
                  &m.cProgramming,
                  &m.dataStructures,
                  &m.mathematics,
                  &m.digitalElectronics,
                  &m.computerNetworks) == 6)
    {
        if (m.studentID == id)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// Add marks for a student
void addMarks(void)
{
    struct StudentMarks m;

    FILE *fp;

    printf("\n========== ADD STUDENT MARKS ==========\n");

    printf("Enter Student ID: ");

    if (scanf("%d", &m.studentID) != 1)
    {
        printf("Invalid Student ID!\n");
        return;
    }

    // Check whether student exists
    if (!studentExists(m.studentID))
    {
        printf("\nStudent ID does not exist!\n");
        return;
    }

    // Check duplicate marks
    if (marksExists(m.studentID))
    {
        printf("\nMarks already exist for this student!\n");
        return;
    }

    printf("\nEnter marks out of 100:\n");

    printf("C Programming: ");
    if (scanf("%f", &m.cProgramming) != 1 ||
        m.cProgramming < 0 || m.cProgramming > 100)
    {
        printf("Invalid marks!\n");
        return;
    }

    printf("Data Structures: ");
    if (scanf("%f", &m.dataStructures) != 1 ||
        m.dataStructures < 0 || m.dataStructures > 100)
    {
        printf("Invalid marks!\n");
        return;
    }

    printf("Mathematics: ");
    if (scanf("%f", &m.mathematics) != 1 ||
        m.mathematics < 0 || m.mathematics > 100)
    {
        printf("Invalid marks!\n");
        return;
    }

    printf("Digital Electronics: ");
    if (scanf("%f", &m.digitalElectronics) != 1 ||
        m.digitalElectronics < 0 || m.digitalElectronics > 100)
    {
        printf("Invalid marks!\n");
        return;
    }

    printf("Computer Networks: ");
    if (scanf("%f", &m.computerNetworks) != 1 ||
        m.computerNetworks < 0 || m.computerNetworks > 100)
    {
        printf("Invalid marks!\n");
        return;
    }

    // Open marks file in append mode
    fp = fopen(MARKS_FILE, "a");

    if (fp == NULL)
    {
        printf("\nError opening marks file!\n");
        return;
    }

    // Save marks
    fprintf(fp, "%d,%.2f,%.2f,%.2f,%.2f,%.2f\n",
            m.studentID,
            m.cProgramming,
            m.dataStructures,
            m.mathematics,
            m.digitalElectronics,
            m.computerNetworks);

    fclose(fp);

    printf("\nStudent marks added successfully!\n");
}


void viewMarks(void)
{
    struct StudentMarks m;

    FILE *fp = fopen(MARKS_FILE, "r");

    if (fp == NULL)
    {
        printf("\nNo marks records found!\n");
        return;
    }

    printf("\n================ STUDENT MARKS ================\n");

    printf("%-8s %-10s %-10s %-10s %-10s %-10s\n",
           "ID", "C", "DS", "MATH", "DE", "CN");

    printf("---------------------------------------------------------------\n");

    while (fscanf(fp, "%d,%f,%f,%f,%f,%f",
                  &m.studentID,
                  &m.cProgramming,
                  &m.dataStructures,
                  &m.mathematics,
                  &m.digitalElectronics,
                  &m.computerNetworks) == 6)
    {
        printf("%-8d %-10.2f %-10.2f %-10.2f %-10.2f %-10.2f\n",
               m.studentID,
               m.cProgramming,
               m.dataStructures,
               m.mathematics,
               m.digitalElectronics,
               m.computerNetworks);
    }

    fclose(fp);
}


static const char *calculateGrade(float percentage)
{
    if (percentage >= 90)
        return "A+";
    else if (percentage >= 80)
        return "A";
    else if (percentage >= 70)
        return "B";
    else if (percentage >= 60)
        return "C";
    else if (percentage >= 50)
        return "D";
    else
        return "F";
}


void calculateResult(void)
{
    struct StudentMarks m;

    int searchID;
    int found = 0;
    int pass = 1;

    float total;
    float percentage;

    FILE *fp = fopen(MARKS_FILE, "r");

    if (fp == NULL)
    {
        printf("\nNo marks records found!\n");
        return;
    }

    printf("\n========== CALCULATE RESULT ==========\n");

    printf("Enter Student ID: ");

    if (scanf("%d", &searchID) != 1)
    {
        printf("\nInvalid Student ID!\n");
        fclose(fp);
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
        if (m.studentID == searchID)
        {
            found = 1;

            total = m.cProgramming +
                    m.dataStructures +
                    m.mathematics +
                    m.digitalElectronics +
                    m.computerNetworks;

            percentage = total / 5.0f;

            // Check passing marks in every subject
            if (m.cProgramming < 35 ||
                m.dataStructures < 35 ||
                m.mathematics < 35 ||
                m.digitalElectronics < 35 ||
                m.computerNetworks < 35)
            {
                pass = 0;
            }

            printf("\n========== STUDENT RESULT ==========\n");

            printf("Student ID : %d\n", m.studentID);

            printf("\nTotal Marks : %.2f / 500\n", total);

            printf("Percentage  : %.2f%%\n", percentage);

            printf("Grade       : %s\n",
                   calculateGrade(percentage));

            if (pass)
                printf("Result      : PASS\n");
            else
                printf("Result      : FAIL\n");

            printf("====================================\n");

            break;
        }
    }

    if (!found)
    {
        printf("\nMarks not found for Student ID %d!\n",
               searchID);
    }

    fclose(fp);
}
