/**
 * 14.Write a program wc.c that reads a file and report how many lines,
 * words, and character appear in it.
 * For the purposes of this program,
 *  a word consists of a consecutive sequence
 * of any characters except white-space characters.
 *
 */
#include <stdio.h>
#include <ctype.h>
#include <string.h>
int main()
{
    FILE *file = fopen("article.txt", "r");
    if (file == NULL)
    {
        printf("This file is not exist.\n");
        return -1;
    }
    int lineNum = 0;
    char line[1000];
    int wordCount = 0;
    int inWord = 0;
    int charsCount = 0;
    while (fgets(line, sizeof(line), file) != NULL)
    {
        lineNum++;
        for (int i = 0; line[i] != '\0'; i++)
        {
            charsCount++;
            if (isspace((unsigned char)line[i]))
            {
                if (inWord == 1)
                {
                    inWord = 0;
                }
            }
            else
            {

                if (inWord == 0)
                {
                    wordCount++;
                }
            }
        }
    }

    printf("File:article.txt\n");
    printf("Lines:%d\n", lineNum);
    printf("Words:%d\n", wordCount);
    printf("Chars:%d\n", charsCount);
    return 0;
}