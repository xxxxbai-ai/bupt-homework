/**
 * 11.Write a program to read words
 * that input by the user and save the words into a text file “Words.txt”.
 *  Try using both fputs and fprintf in your program.
 */

#include <stdio.h>
#include <string.h>
int main()
{
    // 打开文件，若文件不存在则创建，若已有则覆盖
    FILE *file = fopen("Words.txt", "w");
    char word[100];

    if (file == NULL)
    {
        printf("Unable to open the file.");
        return 1;
    }
    printf("Please enter words to save to 'Word.txt'.Type 'exit to exit.");

    while (1)
    {
        printf("Enter a word:\n");
        scanf("%s", word);
        if (strcmp(word, "exit") == 0)
        {
            break;
        }
        fputs(word, file);
        fputs("\n", file);
    }
    fclose(file);
    return 0;
}