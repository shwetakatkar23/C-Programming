#include <stdio.h>

int main(void)
{
    int id, age;
    char name[50], course[50], email[60], phone[15];

    FILE *fp = fopen("data/students.txt", "r");

    if (fp == NULL)
    {
        printf("File opening failed!\n");
        return 1;
    }

    printf("Reading student records...\n");

    while (fscanf(fp, "%d,%49[^,],%d,%49[^,],%59[^,],%14[^\n]",
                  &id, name, &age, course, email, phone) == 6)
    {
        printf("\nID: %d\nName: %s\nAge: %d\nCourse: %s\nEmail: %s\nPhone: %s\n",
               id, name, age, course, email, phone);
    }

    printf("\nFile reading completed!\n");

    fclose(fp);
    return 0;
}
