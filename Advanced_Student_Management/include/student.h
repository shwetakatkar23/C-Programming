
#ifndef STUDENT_H
#define STUDENT_H

// Structure to store student information
struct Student
{
    int id;
    char name[50];
    int age;
    char course[50];
    char email[60];
    char phone[15];
};

// Student management functions
void addStudent(void);
void viewStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);

// Check whether student ID exists
int studentExists(int id);

#endif
