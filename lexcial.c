/*
============================================================================
                            LEXICAL ANALYSER
============================================================================

Project Title   : Lexical Analyser using C
Developed By    : Pavan YDNS
Language Used   : C
Platform        : GCC Compiler / Linux / Windows
Project Type    : Compiler Design 

----------------------------------------------------------------------------
PROJECT DESCRIPTION
----------------------------------------------------------------------------

This project is a simple Mini C Compiler developed using the C programming
language. The compiler performs basic lexical analysis and syntax checking
for C source code files.

It reads a C program line by line, identifies different tokens such as:

    • Keywords
    • Identifiers
    • Operators
    • Delimiters
    • Numbers
    • String Literals
    • Character Constants

The compiler also performs error detection and symbol table management.

----------------------------------------------------------------------------
FEATURES IMPLEMENTED
----------------------------------------------------------------------------

✔ Keyword Detection
✔ Identifier Detection
✔ Symbol Table Creation
✔ Redeclaration Error Checking
✔ Variable Declaration Validation
✔ Binary Number Recognition
✔ Octal Number Recognition
✔ Hexadecimal Number Recognition
✔ Float and Decimal Validation
✔ String Literal Recognition
✔ Character Constant Recognition
✔ Operator and Delimiter Detection
✔ Single-line Comment Handling
✔ Multi-line Comment Handling
✔ Missing Semicolon Detection
✔ Invalid Identifier Detection
✔ Unknown Symbol Detection

----------------------------------------------------------------------------
REAL-TIME APPLICATIONS
----------------------------------------------------------------------------

• Used as a basic foundation for Compiler Design concepts
• Helps understand how programming languages are processed
• Useful for learning Lexical Analysis and Parsing concepts
• Can be extended into a full compiler or interpreter
• Helpful for academic projects and system programming learning

----------------------------------------------------------------------------
FUTURE ENHANCEMENTS
----------------------------------------------------------------------------

• Syntax Tree Generation
• Semantic Analysis
• Intermediate Code Generation
• Optimization Techniques
• Assembly Code Generation
• Error Recovery Mechanism
• Support for Full C Syntax

----------------------------------------------------------------------------
HOW THE PROJECT WORKS
----------------------------------------------------------------------------

1. User provides a C source file as input.
2. Compiler reads the file character by character.
3. Tokens are identified and categorized.
4. Symbol table stores declared variables.
5. Errors are detected during scanning.
6. Output displays token types and error messages.

----------------------------------------------------------------------------
COMPILATION COMMAND
----------------------------------------------------------------------------

gcc compiler.c -o compiler

----------------------------------------------------------------------------
RUN COMMAND
----------------------------------------------------------------------------

./compiler input.c

----------------------------------------------------------------------------
EXAMPLE OUTPUT
----------------------------------------------------------------------------

Line 1 : Keyword -> int
Line 1 : Identifier -> main
Line 2 : Decimal -> 10
Line 3 : Operator -> =
Line 4 : String Literal -> "Hello"

----------------------------------------------------------------------------
ABOUT THE PROJECT
----------------------------------------------------------------------------

This project was developed to strengthen concepts of:
    • Compiler Design
    • Data Structures
    • File Handling
    • String Manipulation
    • Lexical Analysis in C

The project improved problem-solving ability, debugging skills,
logical thinking, and understanding of low-level language processing.

============================================================================
*/

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAXTOK 100      // Maximum token size
#define MAXVAR 300      // Maximum variables in symbol table

/* -------------------------------------------------------------------------
   FUNCTION : errorExit()

   DESCRIPTION:
   Stops the compilation process immediately whenever an error occurs.

   PARAMETERS:
   line -> Stores current line number where error occurred

   RETURNS:
   No return value
------------------------------------------------------------------------- */
void errorExit(int line)
{
    printf("\nCompilation stopped due to error at Line %d\n", line);
    exit(1);
}

/* =========================================================================
                            SYMBOL TABLE SECTION
============================================================================ */

char symbols[MAXVAR][50];   // Stores declared variable names
int symbolCount = 0;        // Total variables count

/* -------------------------------------------------------------------------
   FUNCTION : addSymbol()

   DESCRIPTION:
   Adds declared variables into symbol table.

   PARAMETERS:
   name[] -> Variable name

   RETURNS:
   No return value
------------------------------------------------------------------------- */
void addSymbol(char name[])
{
    for (int i = 0; i < symbolCount; i++)
    {
        if (!strcmp(symbols[i], name))
        {
            return;
        }
    }

    strcpy(symbols[symbolCount++], name);
}

/* -------------------------------------------------------------------------
   FUNCTION : isDeclared()

   DESCRIPTION:
   Checks whether a variable is already declared.

   PARAMETERS:
   name[] -> Variable name

   RETURNS:
   1 -> Declared
   0 -> Not Declared
------------------------------------------------------------------------- */
int isDeclared(char name[])
{
    for (int i = 0; i < symbolCount; i++)
    {
        if (!strcmp(symbols[i], name))
        {
            return 1;
        }
    }

    return 0;
}

/* -------------------------------------------------------------------------
   FUNCTION : isStdFunction()

   DESCRIPTION:
   Checks whether identifier is a standard library function.

------------------------------------------------------------------------- */
int isStdFunction(char *s)
{
    return (!strcmp(s, "printf") ||
            !strcmp(s, "scanf")  ||
            !strcmp(s, "puts")   ||
            !strcmp(s, "gets"));
}

/* =========================================================================
                            KEYWORD SECTION
============================================================================ */

// List of C language keywords
char *keywords[] =
{
 "auto","break","case","char","const","continue","default","do","double",
 "else","enum","extern","float","for","goto","if","int","long","register",
 "return","short","signed","sizeof","static","struct","switch","typedef",
 "union","unsigned","void","volatile","while"
};

/* -------------------------------------------------------------------------
   FUNCTION : isKeyword()

   DESCRIPTION:
   Checks whether given word is a C keyword.

------------------------------------------------------------------------- */
int isKeyword(char *s)
{
    for (int i = 0; i < 32; i++)
    {
        if (!strcmp(keywords[i], s))
        {
            return 1;
        }
    }

    return 0;
}

/* =========================================================================
                            NUMBER VALIDATION
============================================================================ */

/* Check Binary Number (Example: 0b1010) */
int isBinary(char *s)
{
    if (strncmp(s, "0b", 2) != 0)
    {
        return 0;
    }

    for (int i = 2; s[i]; i++)
    {
        if (s[i] != '0' && s[i] != '1')
        {
            return 0;
        }
    }

    return 1;
}

/* Check Octal Number (Example: 0777) */
int isOctal(char *s)
{
    if (s[0] != '0' || strlen(s) == 1)
    {
        return 0;
    }

    for (int i = 1; s[i]; i++)
    {
        if (s[i] < '0' || s[i] > '7')
        {
            return 0;
        }
    }

    return 1;
}

/* Check Hexadecimal Number (Example: 0x1A2F) */
int isHex(char *s)
{
    if (strncmp(s, "0x", 2) != 0)
    {
        return 0;
    }

    for (int i = 2; s[i]; i++)
    {
        if (!isxdigit(s[i]))
        {
            return 0;
        }
    }

    return 1;
}

/* Check Floating Point Number */
int isFloat(char *s)
{
    int dot = 0;

    for (int i = 0; s[i]; i++)
    {
        if (s[i] == '.')
        {
            dot++;
        }
        else if (!isdigit(s[i]))
        {
            return 0;
        }
    }

    return (dot == 1);
}

/* =========================================================================
                                MAIN FUNCTION
============================================================================ */

int main(int argc, char *argv[])
{
    // Validate command line arguments
    if (argc != 2)
    {
        printf("Usage : %s input.c\n", argv[0]);
        return 0;
    }

    // Open input source file
    FILE *fp = fopen(argv[1], "r");

    if (!fp)
    {
        printf("Cannot open file\n");
        return 0;
    }

    int ch, line = 1;
    int lastWasType = 0;
    int expectSemicolon = 0;

    char buffer[MAXTOK];

    /* ---------------------------------------------------------------------
       COMPILER STARTS READING INPUT FILE CHARACTER BY CHARACTER
    --------------------------------------------------------------------- */

    while ((ch = fgetc(fp)) != EOF)
    {
        // Count line numbers
        if (ch == '\n')
        {
            if(expectSemicolon)
            {
                printf("ERROR Line %d : Missing Semicolon\n", line);
                errorExit(line);
            }

            line++;
            continue;
        }

        // Ignore white spaces
        if (isspace(ch))
        {
            continue;
        }

        /* ---------------- PREPROCESSOR DIRECTIVES ---------------- */

        if (ch == '#')
        {
            while ((ch = fgetc(fp)) != EOF && ch != '\n');

            line++;
            continue;
        }

        /* ---------------- COMMENT HANDLING ---------------- */

        if (ch == '/')
        {
            int next = fgetc(fp);

            // Single-line comment
            if (next == '/')
            {
                while ((ch = fgetc(fp)) != EOF && ch != '\n');

                line++;
                continue;
            }

            // Multi-line comment
            if (next == '*')
            {
                int prev = 0;

                while ((ch = fgetc(fp)) != EOF)
                {
                    if (ch == '\n')
                    {
                        line++;
                    }

                    if (prev == '*' && ch == '/')
                    {
                        break;
                    }

                    prev = ch;
                }

                continue;
            }

            ungetc(next, fp);
        }

        /* ---------------- DELIMITER HANDLING ---------------- */

        if (strchr("();,[]{}", ch))
        {
            printf("Line %d : Delimiter -> %c\n", line, ch);

            if(ch == ';')
            {
                expectSemicolon = 0;
            }

            continue;
        }

        /* ---------------- IDENTIFIER / KEYWORD ---------------- */

        if (isalpha(ch))
        {
            int i = 0;

            buffer[i++] = ch;

            while (isalnum(ch = fgetc(fp)))
            {
                buffer[i++] = ch;
            }

            buffer[i] = '\0';

            ungetc(ch, fp);

            // Check keyword
            if (isKeyword(buffer))
            {
                printf("Line %d : Keyword -> %s\n", line, buffer);

                lastWasType = 1;
            }
            else
            {
                printf("Line %d : Identifier -> %s\n", line, buffer);

                // Redeclaration checking
                if (lastWasType)
                {
                    if (isDeclared(buffer))
                    {
                        printf("ERROR Line %d : Redeclaration of %s\n",
                               line, buffer);

                        errorExit(line);
                    }
                    else
                    {
                        addSymbol(buffer);
                    }

                    lastWasType = 0;
                }

                // Variable used before declaration
                else if (!isDeclared(buffer) &&
                         !isStdFunction(buffer))
                {
                    int next = fgetc(fp);

                    ungetc(next, fp);

                    if (next != '(')
                    {
                        printf("ERROR Line %d : %s used before declaration\n",
                               line, buffer);

                        errorExit(line);
                    }
                }
            }

            continue;
        }

        /* ---------------- INVALID IDENTIFIER ---------------- */

        if (ch == '_')
        {
            printf("ERROR Line %d : Identifier cannot start with _\n",
                   line);

            errorExit(line);
        }

        /* ---------------- NUMBER HANDLING ---------------- */

        if (isdigit(ch))
        {
            int i = 0;

            buffer[i++] = ch;

            while (isalnum(ch = fgetc(fp)) || ch == '.')
            {
                buffer[i++] = ch;
            }

            buffer[i] = '\0';

            ungetc(ch, fp);

            if (isBinary(buffer))
            {
                printf("Line %d : Binary -> %s\n", line, buffer);
            }
            else if (isHex(buffer))
            {
                printf("Line %d : Hexadecimal -> %s\n", line, buffer);
            }
            else if (isOctal(buffer))
            {
                printf("Line %d : Octal -> %s\n", line, buffer);
            }
            else if (isFloat(buffer))
            {
                printf("Line %d : Float -> %s\n", line, buffer);
            }
            else
            {
                int valid = 1;

                for (int j = 0; buffer[j]; j++)
                {
                    if (!isdigit(buffer[j]))
                    {
                        valid = 0;
                    }
                }

                if (valid)
                {
                    printf("Line %d : Decimal -> %s\n", line, buffer);
                }
                else
                {
                    printf("ERROR Line %d : Invalid Number %s\n",
                           line, buffer);

                    errorExit(line);
                }
            }

            continue;
        }

        /* ---------------- STRING LITERAL ---------------- */

        if (ch == '"')
        {
            int i = 0;

            while ((ch = fgetc(fp)) != '"' && ch != EOF)
            {
                buffer[i++] = ch;
            }

            buffer[i] = '\0';

            printf("Line %d : String Literal -> \"%s\"\n",
                   line, buffer);

            continue;
        }

        /* ---------------- CHARACTER CONSTANT ---------------- */

        if (ch == '\'')
        {
            char c1 = fgetc(fp);

            fgetc(fp);

            printf("Line %d : Character Constant -> '%c'\n",
                   line, c1);

            continue;
        }

        /* ---------------- OPERATOR HANDLING ---------------- */

        if (strchr("+-*/%=<>!", ch))
        {
            char op[3];

            op[0] = ch;
            op[1] = '\0';

            int n = fgetc(fp);

            if (n == '=' || n == '+' || n == '-')
            {
                op[1] = n;
                op[2] = '\0';
            }
            else
            {
                ungetc(n, fp);
            }

            printf("Line %d : Operator -> %s\n", line, op);

            if(ch == '=')
            {
                expectSemicolon = 1;
            }

            continue;
        }

        /* ---------------- UNKNOWN SYMBOL ---------------- */

        printf("ERROR Line %d : Unknown symbol %c\n", line, ch);

        errorExit(line);
    }

    fclose(fp);

    return 0;
}