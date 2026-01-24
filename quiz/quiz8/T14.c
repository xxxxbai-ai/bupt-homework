/**
 * 14. 编写一个名为 search() 的函数，
 * 该函数接受一个整数数组 arr、数组的大小 size 和一个整数 x 作为输入，
 * 并返回 x 是否存在于 arr 中。在 main() 函数中测试该函数。
 * [数组作为函数参数会退化为指针，丢失数组大小信息]
 **/

#include <stdio.h>
#include <stdbool.h>

#define maxSize 100
bool search(int arr[], int size, int x)
{
    int result = false;
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == x)
        {
            result = true;
        }
    }
    return false;
}

int main()
{
    int arr[maxSize]; // 静态声明数组，最大容量为 100
    int size;         // 实际使用的元素数量
    int x;            // 要查找的目标值

    // 1. 输入实际使用的 Size
    printf("请输入数组中实际要使用的元素数量 (Max %d): ", maxSize);
    if (scanf("%d", &size) != 1 || size <= 0 || size > maxSize)
    {
        printf("输入的大小无效或超出限制。\n");
        return 1;
    }

    // 2. 循环输入实际使用的元素
    printf("请逐个输入 %d 个整数元素:\n", size);
    for (int i = 0; i < size; i++)
    {
        printf("元素 arr[%d]: ", i);
        // 使用 &arr[i] 写入静态数组的元素
        if (scanf("%d", &arr[i]) != 1)
        {
            printf("输入错误。\n");
            return 1;
        }
    }

    // 3. 输入 Target
    printf("请输入要查找的目标值 X: ");
    if (scanf("%d", &x) != 1)
    {
        printf("输入错误。\n");
        return 1;
    }

    // 4. 调用函数
    bool found = search(arr, size, x);

    // 5. 打印结果
    printf("\n--- 搜索结果 ---\n");
    if (found)
    {
        printf("目标值 %d 在数组中找到了。\n", x);
    }
    else
    {
        printf("目标值 %d 未在数组中找到。\n", x);
    }

    return 0;
}