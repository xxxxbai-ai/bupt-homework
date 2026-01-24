/*题干:Write a program to print a right angle triangle pattern using the "*" character.
 The program should use nested loops implemented with
  both for and while loops for the outer and inner loops
 (there is no requirement for which loop should be outer).*/

#include <stdio.h>
/**
 * @file print.c
 * @brief 用*打印直角三角形的程序
 * @author 2025211752
 * @date 2025-11-2
 * @version 1.0
 * @details 本程序实现以下功能：
 * 1.用户输入直角三角形的高（正整数）
 * 2.验证输入的有效性
 * 3.使用嵌套循环打印右对齐的直角三角形：
 *   外层用for循环控制循环行数，内层用while循环控制打印的空格数和*数
 */

/**
 * @brief 这是主函数，函数的入口
 * 此程序使用嵌套循环:for循环和while循环来打印直角三角形
 * @return int函数退出状态（0表示正常）
 * @details 函数流程:
 * 1.表明程序用意
 * 2.提示用户输入正整数
 * 3.进行输入验证
 * 4.计算空格数、星号数，使用嵌套循环打印直角三角形
 */

int main()
{
    int height;         /// 定义直角三角形的高
    int validInput = 0; /// 用于判断是否合法，不合法为0，合法为1
    /// 提示此程序用来打印三角形
    printf("A program to draw a right-angled triangle with *.\n");

    while (!validInput)
    {
        printf("Enter the height(positive integers):\n "); /// 提示用户输入
        int result = scanf("%d", &height);
        int nextChar = getchar(); /// 检查scanf读取整数后的字符
        if (result == 1)
        {
            if (nextChar == '\n')
            {
                if (height > 0)
                {
                    validInput = 1;
                }
                else
                {
                    printf("Error!!Please enter positive integers!!\n");
                }
            }
            else
            {
                printf("Error!!Please enter positive integers!!\n");
                while (getchar() != '\n')
                    ; /// 清除缓冲区
            }
        }
        else
        {
            printf("Error!!Please enter positive integers!!\n");
            while (getchar() != '\n')
                ;
        }
    }

    for (int i = 1; i <= height; i++)
    {
        int space = height - i; /// 计算所需要输入的空格数

        while (space > 0)
        {
            printf(" ");
            space--;
        }

        int stars = i;
        while (stars > 0)
        {
            printf("*");
            stars--;
        }
        printf("\n"); /// 换行，准备下一行的打印
    }

    return 0; /// 程序正常结束，返回0
}