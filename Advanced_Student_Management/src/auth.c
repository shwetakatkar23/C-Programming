
#include <stdio.h>
#include <string.h>
#include "../include/auth.h"

int login(void)
{
    char username[30];
    char password[30];

    // Demo login credentials
    const char correctUsername[] = "admin";
    const char correctPassword[] = "admin123";

    printf("\n========== STUDENT MANAGEMENT LOGIN ==========\n");

    printf("Enter username: ");
    if (scanf("%29s", username) != 1)
    {
        printf("\nInvalid username input!\n");
        return 0;
    }

    printf("Enter password: ");
    if (scanf("%29s", password) != 1)
    {
        printf("\nInvalid password input!\n");
        return 0;
    }

    getchar(); // Consume leftover newline after password

    if (strcmp(username, correctUsername) == 0 &&
        strcmp(password, correctPassword) == 0)
    {
        return 1;
    }

    return 0;
}
