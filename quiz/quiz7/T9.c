/**
 * 10. 定义一个学生成绩结构体，
 * 该结构体包含三个成员变量：姓名、学号和三门课程的成绩，
 * 数据类型分别为字符串、整数和浮点型数组。声明一个学生成绩结构体变量，
 * 并从键盘输入该学生的姓名、学号和三门课程的成绩。

 */

#include<stdio.h>
#include<string.h>
typedef struct studentScore
{
    char name[50];
    unsigned int id;
    float scores[3];
}studentScore;

int main(){
    studentScore s;
    printf("请输入学生姓名:\n");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0';

    printf("请输入学生学号:\n");
    scanf("%u", &s.id);

    for (int i = 0; i < 3; i++)
    {
        printf("请输入第%d门科目成绩:\n", i+1);
        scanf("%f", &s.scores[i]);
        while (getchar()!= '\n');
    }
    printf("姓名:%s\n", s.name);
    printf("学号: %u\n", s.id);
    printf("成绩: ");
    for (int i = 0; i < 3; i++) {
        printf("%.2f", s.scores[i]);  // 添加循环输出每门成绩
        if (i < 2) printf(", ");
    }
    printf("\n");
    
    return 0;
}
