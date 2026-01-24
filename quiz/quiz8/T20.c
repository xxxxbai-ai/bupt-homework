/**
 * 20.	Student Score Statistics.
 * Define a struct Student that includes
 * name (string) and score (integer).
 *  Write a function averageScore()
 * which receives an array of Student type
 * and its length through pointers, calculates
 * and returns the average score of all students.


 */

#include <stdio.h>

typedef struct Student
{
    char name[100];
    int score;
} Student;

double averageScore(Student *students, int len)
{
    int total = 0;
    if (students == NULL)
    {
        printf("输入错误\n");
        return -1.0;
    }
    for (int i = 0; i < len; i++)
    {
        total += students[i].score;
    }
    double result = (double)total / len;
    return result;
}
int main()
{
    int n;
    printf("请输入学生人数: ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("人数必须大于0\n");
        return 1;
    }

    Student students[n];

    printf("\n请输入学生信息：\n");
    for (int i = 0; i < n; i++)
    {
        printf("--- 学生 %d ---\n", i + 1);
        printf("姓名: ");
        scanf("%s", students[i].name);

        printf("成绩: ");
        scanf("%d", &students[i].score);
    }

    printf("序号\t姓名\t\t成绩\n");
    for (int i = 0; i < n; i++)
    {
        printf("%d\t%-10s\t%d\n", i + 1, students[i].name, students[i].score);
    }

    double avg = averageScore(students, n);
    if (avg >= 0)
    {
        printf("\n%d名学生的平均成绩: %.2f分\n", n, avg);
    }
    return 0;
}
