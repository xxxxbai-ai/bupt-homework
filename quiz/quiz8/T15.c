#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

void sorting(int arr[], int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}
int main()
{
    int size1;
    printf("请输入数组1的长度:");
    if (scanf("%d", &size1) != 1)
    {
        printf("输入错误");
        return 1;
    }
    int arr1[size1];
    printf("请输入数组中的元素(整型):");
    for (int i = 0; i < size1; i++)
    {
        printf("请输入第%d号元素:", i);
        if (scanf("%d", &arr1[i]) != 1)
        {
            printf("输入无效");
            return 1;
        }
    }
    int size2;
    printf("请输入数组2的长度:");
    if (scanf("%d", &size2) != 1)
    {
        printf("输入错误");
        return 1;
    }
    int arr2[size2];
    printf("请输入数组中的元素(整型):");
    for (int i = 0; i < size2; i++)
    {
        printf("请输入第%d号元素:", i);
        if (scanf("%d", &arr2[i]) != 1)
        {
            printf("输入无效");
            return 1;
        }
    }

    if (size1 != size2)
    {
        printf("不相等");
    }
    if (size1 == size2)
    {
        sorting(arr1, size1);
        sorting(arr2, size2);
        bool result = true;
        for (int i = 0; i < size1; i++)
        {
            if (arr1[i] != arr2[i])
            {
                result = false;
                break;
            }
        }
        if (!result)
        {
            printf("不相等");
        }
        else
        {
            printf("相等");
        }
    }
    return 0;
}