
#include <stdio.h>

#include "../include/auth.h"
#include "../include/student.h"
#include "../include/marks.h"
#include "../include/search.h"
#include "../include/report.h"

int main(void)
{
    int choice;
    int ch;

    if (!login())
    {
        printf("\nLogin failed! Invalid credentials.\n");
        return 0;
    }

    printf("\nLogin successful!\n");
    printf("Welcome to Student Management System!\n");

    do
    {
        printf("\n\n============================================\n");
        printf("       STUDENT MANAGEMENT SYSTEM\n");
        printf("============================================\n");

        printf("\n------ STUDENT MANAGEMENT ------\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");

        printf("\n------ MARKS MANAGEMENT ------\n");
        printf("6. Add Student Marks\n");
        printf("7. View Student Marks\n");
        printf("8. Calculate Student Result\n");

        printf("\n------ ADVANCED SEARCH ------\n");
        printf("9. Search by Name\n");
        printf("10. Search by Course\n");

        printf("\n------ SORTING ------\n");
        printf("11. Sort Students by ID\n");
        printf("12. Sort Students by Name\n");

        printf("\n------ REPORTS AND STATISTICS ------\n");
        printf("13. Total Students\n");
        printf("14. Class Average\n");
        printf("15. Display Class Topper\n");
        printf("16. Pass/Fail Statistics\n");

        printf("\n0. Exit");
        printf("\n\nEnter your choice: ");
        fflush(stdout);

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Please enter a number.\n");

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                // Clear invalid input
            }

            if (ch == EOF)
                break;

            continue;
        }

        switch (choice)
        {
            case 1:
                addStudent();
                break;

           case 2:
    printf("\nDEBUG 1: Calling viewStudents\n");
    fflush(stdout);

    viewStudents();

    printf("\nDEBUG 2: Returned from viewStudents\n");
    fflush(stdout);
    break;
            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                addMarks();
                break;

            case 7:
                viewMarks();
                break;

            case 8:
                calculateResult();
                break;

            case 9:
                searchByName();
                break;

            case 10:
                searchByCourse();
                break;

            case 11:
                sortStudentsByID();
                break;

            case 12:
                sortStudentsByName();
                break;

            case 13:
                totalStudents();
                break;

            case 14:
                calculateClassAverage();
                break;

            case 15:
                displayTopper();
                break;

            case 16:
                displayPassFailStatistics();
                break;

            case 0:
                printf("\nThank you for using Student Management System!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}

