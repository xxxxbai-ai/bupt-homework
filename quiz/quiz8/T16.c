/**
 * 16. Write a function stringLen()\
 *  that takes a string str as input,
 *  and returns the length of str.8
 * */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int stringLen(const char arr[])
{
    int length = 0;
    for (int i = 0; arr[i] != '\0'; i++)
    {
        length++;
    }
    return length;
}
int main()
{

    char arr[100];
    printf("请输入一串字符:\n");
    if (fgets(arr, sizeof(arr), stdin) == NULL)
    {
        fprintf(stderr, "输入错误!!\n");
        return 1;
    }
    arr[strcspn(arr, "\n")] = '\0';
    int result = stringLen(arr);
    printf("长度是:%d\n", result);
    return 0;
}