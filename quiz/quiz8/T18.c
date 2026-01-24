/**
 * Write a function char* concatenateStrings(char* s1, char* s2);
 * which concatenate two strings.
 * The function will allocate memory to store the concatenated strings.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
char *concatenateStrings(char *s1, char *s2)
{
    if (s1 == NULL || s2 == NULL)
    {
        return NULL;
    }
    size_t len1 = strlen(s1);
    size_t len2 = strlen(s2);
    char *result = (char *)malloc((len1 + len2) * sizeof(char) + 1);
    if (result == NULL)
    {
        printf("分配内存失败\n");
        return NULL;
    }
    strcpy(result, s1);
    strcat(result, s2);

    return result;
}

int main()
{
    char arr1[100];
    printf("请输入字符串1:\n");
    if (fgets(arr1, sizeof(arr1), stdin) == NULL)
    {
        printf("输入错误\n");
        return 1;
    }
    arr1[strcspn(arr1, "\n")] = '\0';
    char arr2[100];
    printf("请输入字符串2:\n");
    if (fgets(arr2, sizeof(arr2), stdin) == NULL)
    {
        printf("输入错误\n");
        return 1;
    }
    arr2[strcspn(arr2, "\n")] = '\0';

    char *result = concatenateStrings(arr1, arr2);
    if (result != NULL)
    {
        printf("拼合后的字符串是: %s\n", result);
        free(result);
    }
    else
    {
        printf("拼接失败！\n");
        return 1;
    }
    return 0;
}