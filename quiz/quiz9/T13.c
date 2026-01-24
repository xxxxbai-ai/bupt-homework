/**
 * 13.Based on Quiz12, write a function search(char* keyword)
 * to search keyword in “Words.txt”.
 * If find, print out the line that contains the keyword.
 */
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
void search(char *keyword)
{
    FILE *file = fopen("Words.txt", "r");
    if (file == NULL)
    {
        printf("This file is not exist.");
        return;
    }
    char line[100];
    int found = 0;
    int lineNum = 1;
    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (strstr(line, keyword) != NULL)
        {
            printf("第%d行:%s", lineNum, line);
            found = 1;
        }
        lineNum++;
    }
    if (found == 0)
    {
        printf("没找到单词%s", keyword);
    }
    fclose(file);
}
int main()
{
    char keyword[1000];
    printf("请输入要查找的单词:\n");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';
    search(keyword);
    return 0;
}