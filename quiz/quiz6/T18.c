#include<stdio.h>
#include<string.h>

#define studentNum 10
#define courseNum 3
int main(){
    char names[studentNum][50];
    float score[studentNum][courseNum];
    float average[studentNum];
    for (int i = 0; i < studentNum; i++)
    {
        printf("请输入第%d位学生姓名:\n", i + 1);
        scanf("%49s", names[i]);
        for (int j = 0; j < courseNum; j++)
        {
            printf("请输入%s第%d门课的分数:\n", names[i], j+1);
            scanf("%f", &score[i][j]);
        }
    }

    for (int i = 0; i < studentNum; i++)
    {
        float sum = 0;
        for (int j = 0; j < courseNum; j++)
        {

            sum = sum + score[i][j];
        }
        average[i]= sum / courseNum;
    }

    printf("每个学生的姓名和平均分如下：\n");
    for (int i = 0; i < studentNum; i++) {
        printf("学生姓名: %s, 平均分: %.2f\n", names[i], average[i]);
    }
    return 0;
}