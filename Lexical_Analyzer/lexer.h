
#ifndef LEXER_H
#define LEXER_H

// Header files
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Maximum token size
#define MAX_TOKEN 100

// Function declarations
void lexical_analyzer(FILE *fp);
int is_keyword(char *word);

// Structure to store token and its type
typedef struct
{
    char token[MAX_TOKEN];
    char type[30];
} Token;

// Enum for token categories
typedef enum
{
    KEYWORD,
    IDENTIFIER,
    OPERATOR,
    NUMBER
} TokenType;

#endif
