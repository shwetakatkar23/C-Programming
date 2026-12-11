
#include "lexer.h"

// Array of C language keywords
char *keywords[] = {
    "auto", "break", "case", "char", "const",
    "continue", "default", "do", "double", "else",
    "enum", "extern", "float", "for", "goto",
    "if", "int", "long", "register", "return",
    "short", "signed", "sizeof", "static", "struct",
    "switch", "typedef", "union", "unsigned", "void",
    "volatile", "while"
};

// Function to print token and its type
void print_token(const char *token, const char *type)
{
    printf("| %-20s | %-23s |\n", token, type);
}

// Function to print single-character symbols
void print_symbol(char symbol, const char *type)
{
    char token[2] = {symbol, '\0'};
    print_token(token, type);
}

// Function to check whether token is a keyword
int is_keyword(char *word)
{
    size_t i;

    for (i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++)
    {
        if (strcmp(word, keywords[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}

// Function to check integer constant
int is_integer(char *word)
{
    size_t i;

    if (word[0] == '\0')
        return 0;

    for (i = 0; word[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)word[i]))
            return 0;
    }

    return 1;
}

// Function to check floating-point constant
int is_float(char *word)
{
    size_t i;
    int dot = 0, digit = 0;

    for (i = 0; word[i] != '\0'; i++)
    {
        if (word[i] == '.')
            dot++;
        else if (isdigit((unsigned char)word[i]))
            digit++;
        else
            return 0;
    }

    return (dot == 1 && digit > 0);
}

// Function to process and identify a token
void process_token(char *token)
{
    if (is_keyword(token))
        print_token(token, "Keyword");

    else if (is_integer(token))
        print_token(token, "Integer Constant");

    else if (is_float(token))
        print_token(token, "Float Constant");

    else
        print_token(token, "Identifier");
}

// Main lexical analyzer function
void lexical_analyzer(FILE *fp)
{
    int ch;
    char token[MAX_TOKEN];
    int i = 0;

    printf("+----------------------+-------------------------+\n");
    printf("| Token                | Type                    |\n");
    printf("+----------------------+-------------------------+\n");

    while ((ch = fgetc(fp)) != EOF)
    {
        // Skip preprocessor directive lines
        if (ch == '#')
        {
            while ((ch = fgetc(fp)) != EOF && ch != '\n')
            {
                // Skip directive characters
            }

            continue;
        }

        // Build tokens using letters, digits, underscore and dot
        if (isalnum((unsigned char)ch) || ch == '_' || ch == '.')
        {
            if (i < MAX_TOKEN - 1)
            {
                token[i++] = (char)ch;
            }
        }
        else
        {
            // Process completed token
            if (i > 0)
            {
                token[i] = '\0';
                process_token(token);
                i = 0;
            }

            // Skip whitespace
            if (isspace((unsigned char)ch))
                continue;

            // Arithmetic and increment/decrement operators
            if (ch == '+' || ch == '-')
            {
                int next = fgetc(fp);

                if (next == ch)
                {
                    if (ch == '+')
                        print_token("++", "Increment Operator");
                    else
                        print_token("--", "Decrement Operator");
                }
                else
                {
                    print_symbol((char)ch, "Arithmetic Operator");

                    if (next != EOF)
                        ungetc(next, fp);
                }
            }

            // Multiplication and division operators
            else if (ch == '*' || ch == '/')
            {
                print_symbol((char)ch, "Arithmetic Operator");
            }

            // Assignment and equality operators
            else if (ch == '=')
            {
                int next = fgetc(fp);

                if (next == '=')
                    print_token("==", "Relational Operator");
                else
                {
                    print_token("=", "Assignment Operator");

                    if (next != EOF)
                        ungetc(next, fp);
                }
            }

            // Less than operators
            else if (ch == '<')
            {
                int next = fgetc(fp);

                if (next == '=')
                    print_token("<=", "Relational Operator");
                else
                {
                    print_token("<", "Relational Operator");

                    if (next != EOF)
                        ungetc(next, fp);
                }
            }

            // Greater than operators
            else if (ch == '>')
            {
                int next = fgetc(fp);

                if (next == '=')
                    print_token(">=", "Relational Operator");
                else
                {
                    print_token(">", "Relational Operator");

                    if (next != EOF)
                        ungetc(next, fp);
                }
            }

            // Not and not-equal operators
            else if (ch == '!')
            {
                int next = fgetc(fp);

                if (next == '=')
                    print_token("!=", "Relational Operator");
                else
                {
                    print_symbol('!', "Logical Operator");

                    if (next != EOF)
                        ungetc(next, fp);
                }
            }

            // Special symbols
            else if (ch == ';' || ch == ',' ||
                     ch == '(' || ch == ')' ||
                     ch == '{' || ch == '}' ||
                     ch == '[' || ch == ']')
            {
                print_symbol((char)ch, "Special Symbol");
            }
        }
    }

    // Process last token before EOF
    if (i > 0)
    {
        token[i] = '\0';
        process_token(token);
    }

    printf("+----------------------+-------------------------+\n");
}
