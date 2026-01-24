/**
 * 10. 基于测验9，计算该学生的总成绩和平均成绩并输出。
 * 然后修改程序，将代码封装成两个函数：sumScore() 和 averageScore()，
 * 这两个函数接受一个学生成绩结构体类型的参数。


 */

#include<stdio.h>
#include<string.h>
typedef struct studentScore
{
    char name[50];
    unsigned int id;
    float scores[3];
}studentScore;

float sumScore(studentScore s){
    float sum = 0;
    for (int i = 0; i < 3; i++)
    {
        sum += s.scores[i];
    }
    return sum;
}

float averageScore(studentScore s)
{
    return sumScore(s) / 3;
}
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
    printf("总成绩:%.2f\n",sumScore(s));
    printf("平均成绩:%.2f\n", averageScore(s));
    
    return 0;
}
