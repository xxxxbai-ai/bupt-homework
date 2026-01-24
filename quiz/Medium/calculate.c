#include<stdio.h>
/**
 * @file calculate.c
 * @brief 三整数的求和和求平均值程序
 * 该程序在三次迭代中提示用户输入三个整数，计算并输出它们的和与平均值。
 * 使用do-while循环控制迭代次数
 * @author 白天娇
 * @date 2025.11.2
 * @version 1.0
 * /

 /*
 * @brief 该函数是一个计算函数，用户输入三个整数并判断是否输入合法
 * 若合法，进行计算三数之和和三数的平均值；若不合法清除缓存区并提醒用户正确输入
 * @note 该函数没有参数、没有返回值
 * @note 该函数会循环运行直至输入三个符合要求的整数且每次迭代都会重置所有变量
 * 
 * 函数流程：
 * 1.提醒用户正确输入三个整数
 * 2.判断用户输入是否合法，若不合法提醒用户正确输入
 * 3.计算总和和平均值
 * 4.以格式化输入结果
 */
void calculate(){
    int a, b, c;
    double sum, average;
    int validInput = 0;///初始时定义合法输入为0,合法为1，不合法为0

    while(!validInput){
        printf("Please enter three integers a, b, and c in sequence (separated by spaces):\n");

        if(scanf("%d %d %d", &a, &b, &c) == 3){
                validInput = 1;///即输入有效
                sum = a + b + c;
                average = sum / 3.0;///使用3.0保证浮点数除法
                printf("Sum: %.0f,Average: %.2f\n", sum, average);
        
        }else{
            printf("Input error. Please enter an integer!\n");
            while(getchar() != '\n');///清除缓冲区中剩余字符
        }
    } 
}
/**
 * @brief 这是主函数，程序的入口
 * 该函数控制程序执行三次计算过程，每次调用calculate()函数获取用户输入并计算结果。
 * @return int 程序退出状态（0表示正常退出）
 */
int main(){
    int iteration = 0;///定义初始时迭代数为0

    do{
        calculate();///符合条件后进行计算
        iteration++;///迭代数加一
    }while(iteration<3);///当迭代数小于3时循环一直进行
    return 0; 
}
