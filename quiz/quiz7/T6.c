/**
 * 6. 声明一个学生结构体变量，并从键盘输入该学生的信息，然后输出该学生的信息。
 */

#include<stdio.h>

typedef struct Student
{
    char name[50];
    unsigned int studentID;
    int age;
    float grade
}Student;

int main(){
    Student s;
    printf("请输入学生姓名:\n");
    fgets(s.name, sizeof(s.name),stdin);
    s.name[strcspn(s.name,"\n")] = '\0';

    printf("请输入学生学号:\n");
    scanf("%u", &s.studentID);
    printf("请输入学生年龄:\n");
    scanf("%d", &s.age);

    printf("请输入学生成绩:\n");
    scanf("%.2f", &s.grade);

    while (getchar != '\n')
    {
        printf("\n学生信息详情:\n");
        printf("姓名: %s\n", s.name);
        printf("学号: %u\n", s.studentID);
        printf("年龄: %d\n", s.age);
        printf("成绩: %.2f\n", s.grade);
    }
    return 0;
    
}