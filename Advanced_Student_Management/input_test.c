#include <stdio.h>

int main(void)
{
    int num;

    printf("Enter a number: ");
    fflush(stdout);

    int result = scanf("%d", &num);

    printf("\nscanf result: %d\n", result);

    if (result == 1)
    {
        printf("You entered: %d\n", num);
    }

    return 0;
}
