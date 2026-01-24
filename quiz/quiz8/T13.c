/**
 * 13. Write a function void findMaxMin
 * (int x, int y, int z, int *max, int *min);
which finds the maximum and minimum from x, y and z.
The function return the two values by its parameters max and min.
Test the function in main().[利用函数参数传出多个“返回值”]
*/

#include <stdio.h>
void findMaxMin(int x, int y, int z, int *max, int *min)
{

    *max = x;
    *min = x;

    if (y > *max)
    {
        *max = y;
    }
    if (y < *min)
    {
        *min = y;
    }
    if (z < *min)
    {
        *min = z;
    }
    if (z > *max)
    {
        *max = z;
    }
}
int main()
{
    int x, y, z;
    int maxNum;
    int minNum;
    printf("请输入三个整数x, y, z:\n");
    if (scanf("%d %d %d", &x, &y, &z) != 3)
    {
        printf("输入错误，请重试。\n");
        return 1;
    }

    printf("初始值:%d %d %d", x, y, z);
    findMaxMin(x, y, z, &maxNum, &minNum);
    printf("最大值: %d\n", maxNum);
    printf("最小值: %d\n", minNum);
    return 0;
}