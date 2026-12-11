
#include "lexer.h"

int main(int argc, char *argv[])
{
    FILE *fp;

    // Check whether input filename is provided
    if (argc != 2)
    {
        printf("Usage: ./lexer input.c\n");
        return 1;
    }

    // Open the source file in read mode
    fp = fopen(argv[1], "r");

    // Check whether file opened successfully
    if (fp == NULL)
    {
        perror("Error: Unable to open the file");
        return 1;
    }

    // Call lexical analyzer
    lexical_analyzer(fp);

    // Close the file
    fclose(fp);

    return 0;
}
