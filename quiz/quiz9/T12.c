/**
 * 12.Write a function countWords(),
 *  open “Words.txt” and count how many words are there in the file.
 *  Try using both fgets and fscanf.
 *  You also need to deal with the situation that the file does NOT exist.

 */
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

int countWordsWithFgets()
{
    FILE *file = fopen("Words.txt", "r");
    if (file == NULL)
    {
        printf("The file is not exist.\n");
        return -1;
    }
    char word[100];
    int count = 0;
    int inWord = 0; // 是否在单词中,为0则不在
    while (fgets(word, sizeof(word), file) != NULL)
    {
        for (int i = 0; word[i] != '\0'; i++)
        {
            if (isspace((unsigned char)word[i]))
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
                    count++;
                    inWord = 1;
                }
            }
        }
    }

    fclose(file);
    return count;
}
int countWordWithFscanf()
{
    FILE *file = fopen("Words.txt", "r");
    if (file == NULL)
    {
        printf("THis file is not exist.\n");
        return -1;
    }
    int count = 0;
    char word[100];
    int inWord = 0;
    while (fscanf(file, "%99s", word) == 1)
    {
        count++;
    }
    fclose(file);
    return count;
}
int main()
{
    int numWords = countWordsWithFgets();
    if (numWords >= 0) // 检查文件是否存在
    {
        printf("Use fgets:\n");
        printf("The number of words in the file is: %d\n\n", numWords);
    }

    int wordNum = countWordWithFscanf();
    if (wordNum >= 0) // 检查文件是否存在
    {
        printf("Use fscanf:\n");
        printf("The number of words in the file is: %d\n\n", wordNum);
    }

    return 0;
}