/**
 * Write a program that stores 10 integers using a one-dimensional array and sorts these integers in ascending or descending order.

 */


#include<stdio.h>
#include<ctype.h>
int main(){
    int str[10];
    printf("请输入十个整数，中间以空格隔开:");
    int valid = 1;
    /// 输入验证
    for (size_t i = 0; i < 10; i++) {
        if (scanf("%d", &str[i]) != 1) {
            valid = 0;
            while (getchar() != '\n');
            break;
        }
    }
    if (valid)
    {
        for (size_t i = 0; i < 9; i++)
        {
            for (size_t j = 0; j < 9 - i; j++)
            {
                if (str[j] > str[j+1])
                {
                    int temp = str[j];
                    str[j] = str[j+1];
                    str[j+1] = temp;

                }
            }
        }
        printf("排序好的十个数为:\n");
        for (size_t i = 0; i < 10; i++)
        {
            printf("%d ", str[i]);
        }
        

    }else
    {
        printf("输入无效");
    }
    return 0;
}