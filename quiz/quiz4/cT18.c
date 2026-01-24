#include<stdio.h>
#define Rows 8
int main(){
    for(int i=1;i<=4;i++){
        for(int j=1;j<=i;j++){
            printf("*");
        }
    printf("\n");}

    //输出前四行
    //输入后八行，2n-1个*，补空格,计算空格数保证居中
    int maxWidth = Rows * 2 - 1;
    for(int i=1;i<=Rows;i++){
        int num=i*2-1;//计算*数
        int space= (maxWidth - num)/2;//计算左侧空格数
        for(int j=0;j<space;j++){
            printf(" ");
        }
        for(int j=0;j<num;j++){
            printf("*");
        }
        printf("\n");

    }
}
