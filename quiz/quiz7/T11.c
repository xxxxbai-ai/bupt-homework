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

float calcAverage(int studentsNum, studentScore student[])
{
    float totalSum = 0;
    for( int i = 0; i < studentsNum; i++)
    {
        totalSum += sumScore(student[i]);
    }
    return totalSum / studentsNum;  
}
int main(){
    studentScore student[3];
    int studentsNum = 0;
    printf("请输入学生人数(小于三):\n");
    scanf("%d", &studentsNum);
    if (studentsNum > 3) {
        printf("学生人数不能超过3个!\n");
        return 1;
    }
    for (int i = 0; i < studentsNum; i++)
    {
    printf("请输入学生姓名:\n");
    while(getchar() != '\n');
    fgets(student[i].name, sizeof(student[i].name), stdin);
    student[i].name[strcspn(student[i].name, "\n")] = '\0';
    
    printf("请输入学生学号:\n");
    scanf("%u", &student[i].id);

    for (int j = 0; j < 3; j++)
    {
        printf("请输入第%d门科目成绩:\n", j+1);
        scanf("%f", &student[i].scores[j]);
        while (getchar()!= '\n');
    }
    }
    for (int i = 0; i < studentsNum; i++) 
    {
        printf("\n学生%d - 姓名: %s, 学号: %u, 成绩: ", i + 1, student[i].name, student[i].id);
        for (int j = 0; j < 3; j++) {
            printf("%.2f", student[i].scores[j]);
            if (j < 2) printf(", ");
        }
        printf("\n");
        printf("总成绩: %.2f\n", sumScore(student[i]));
        printf("平均成绩: %.2f\n", averageScore(student[i]));
    }
    printf("\n所有学生的平均成绩: %.2f\n", calcAverage(student, studentsNum));
    return 0;
}
