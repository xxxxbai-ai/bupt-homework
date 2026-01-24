/**
 * 17.	Write a program that takes an integer n
 * as input from the keyboard, then dynamically allocates memory
 * for n integers, reads n integers from the keyboard,
 * and finally frees the memory.


 */

#include <stdio.h>
#include <stdlib.h>
int main()
{
    int n;
    printf("请输入一个整数n:\n");
    if (scanf("%d", &n) != 1)
    {
        printf("请输入整数!!\n");
        return 1;
    }
    int *arr = (int *)malloc(n * sizeof(int));
    if (arr == NULL)
    {
        printf("动态分配失败\n");
        return 1;
    }
    for (int i = 0; i < n; i++)
    {
        printf("请输入第%d个整数:\n", i + 1);
        if (scanf("%d", &arr[i]) != 1)
        {
            printf("请输入整数\n");
            free(arr);
            arr = NULL;
            return 1;
        }
    }
    free(arr);
    arr = NULL;
    return 0;
}