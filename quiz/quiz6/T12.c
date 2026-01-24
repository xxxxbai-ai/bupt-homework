/**
 * 编写一个程序，创建一个 3x3 的二维整数数组，并且
 * 1) 使用单循环遍历并打印所有元素；
 * 2) 使用嵌套循环遍历该数组，并打印每个元素。

 */
#include<stdio.h>
int main(){
    int str[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    printf("单循环\n");
    for (int i = 0; i < 9; i++)
    {
        int row = i / 3;
        int col = i % 3;
        printf(" %d", str[row][col]);
    }

    printf("\n");
    
    printf("嵌套循环打印\n");
    for (int i = 0;i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            printf(" %d", str[i][j]);
        }
        printf("\n");
    }
}