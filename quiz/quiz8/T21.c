/**
 * 21.	Write a program that reads simple data declarations
 * and responds with the amount of memory
 * that would be allocated to that variable. For example,
 * the following sample run shows the output of the program for two possible input lines:

Each input line should consist of:
1)	A type name, which must be one of the following
: char, int, short, long, float, or double.
(You can obtain the sizes of these types by using the sizeof operator.)
2)	One or more individual declaration specifications
(as outlined below) separated by commas.
3)	A semicolon marking the end of the line.

Your program should exit if it reads a blank input line.
The individual declaration specifications must consist of a variable name, which
can be modified in either or both of the following ways:
1)	Preceded by an asterisk, to indicate a pointer variable
2)	Followed by an integer enclosed in brackets, to indicate an array

 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

const size_t POINTER_SIZE = sizeof(char *); // define the size of pointers

size_t getType(const char *typeName)
{
    if (strcmp(typeName, "char") == 0)
    {
        return sizeof(char);
    }
    if (strcmp(typeName, "int") == 0)
    {
        return sizeof(int);
    }
    if (strcmp(typeName, "double") == 0)
    {
        return sizeof(double);
    }
    if (strcmp(typeName, "float") == 0)
    {
        return sizeof(float);
    }
    if (strcmp(typeName, "short") == 0)
    {
        return sizeof(short);
    }
    if (strcmp(typeName, "long") == 0)
    {
        return sizeof(long);
    }
    return 0;
}

size_t extractionType(char *line)
{
    char typeName[32];
    char *typeEnd = line;
    while (*typeEnd != '\0' && !isspace(*typeEnd))
    {
        typeEnd++;
    }

    size_t typeLen = typeEnd - line;
    strncpy(typeName, line, typeLen);
    typeName[typeLen] = '\0';

    size_t typeSize = getType(typeName);
    if (typeSize == 0)
    {
        fprintf(stderr, "error,unkown type name:%s", typeName);
        return 0;
    }

    char *declaration = typeEnd;
    while (*declaration != '\0' && isspace(*declaration))
    {
        declaration++;
    }

    if (strchr(line, ";") == NULL)
    {
        fprintf(stderr, "ERROR");
        return 0;
    }

    size_t totalSize = 0;
    char *token;
    token = strtok(declaration, ",;");
    while (token != NULL)
    {
        char *decl = token;
        while (*decl == ' ')
        {
            decl++;
        }

        int isPointer = 0;
        int arrSize = 1;
        if (*decl == '*')
        {
            isPointer = 1;
            decl++;
            if (*decl == ' ')
            {
                decl++;
            }
        }

        char *start = strchr(decl, '[');
        if (start != NULL)
        {
            char *end = strchr(start, ']');
            char numStr[16];
            size_t len = end - start - 1;
            strncpy(numStr, start + 1, len);
            numStr[len] = '\0';
            arrSize = atoi(numStr);
            if (arrSize <= 0)
            {
                fprintf(stderr, "ERROR");
                return 0;
            }
        }
        size_t elementSize = isPointer ? POINTER_SIZE : typeSize;
        totalSize += (size_t)arrSize * elementSize;
        token = strtok(NULL, ",;");
    }
    return totalSize;
}

int main()
{
    char line[500];
    printf("Pointer size: %zu bytes.\n", POINTER_SIZE);
    printf("Enter declaration line (e.g., int *p, arr[10]; or a blank line to exit):\n");

    while (fgets(line, sizeof(line), stdin))
    {

        line[strcspn(line, "\n")] = 0;

        if (strlen(line) == 0)
        {
            printf("Program exiting.\n");
            break;
        }

        size_t totalSize = extractionType(line);

        if (totalSize > 0)
        {
            printf("Memory allocated: %zu bytes\n", totalSize);
        }
        else if (totalSize == 0 && strchr(line, ';') != NULL)
        {
            printf("Memory allocated: 0 bytes (e.g., zero-size array or simple variable error)\n");
        }

        printf("Enter next declaration line (or a blank line to exit):\n");
    }
    return 0;
}