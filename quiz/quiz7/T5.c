/**
 * 5. 定义一个学生结构体，
 * 该结构体包含四个成员变量：姓名、学号、年龄和成绩，
 * 其数据类型分别为字符串、整数、整数和浮点数。你无需编写 `main()` 函数。

 */
#include<stdio.h>
#include<string.h>
typedef struct student
{
    char name[50];
    unsigned int studentID;
    int age;
    float grade;
}student;
