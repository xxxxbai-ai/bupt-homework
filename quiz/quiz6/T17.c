/**
 * 17.	二维数组的操作：
 * Write a program that creates a 3x3 two-dimensional integer array, 
 * finds and prints the maximum and minimum values within the array.
 * */



#include<stdio.h>
#include<limits.h>
#define Row 3
#define Col 3
int main(){
    char arr[Row][Col];

    printf("请输入九个整数:");
    for (int i = 0; i < Row; i++)
    {
        for (int j = 0;j < Col; j++)
        {
            printf("输入第%d行, 第%d列的元素: ", i + 1, j + 1);
            scanf("%d", &arr[i][j]);
        }
        printf("\n");
    }
        /// 查找最大值和最小值
    int max = INT_MIN; /// 初始化为最小可能整数
    int min = INT_MAX; /// 初始化为最大可能整数
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (arr[i][j] > max) {
                max = arr[i][j];
            }
            if (arr[i][j] < min) {
                min = arr[i][j];
            }
        }
    }
    
    /// 输出结果
    printf("\n最大值: %d\n", max);
    printf("最小值: %d\n", min);
    
    return 0;

}