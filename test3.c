#include <stdio.h>
int main(){
    int N,i=1,result=1;
    printf("输入一个正整数N:");
    scanf("%d",&N);
    do {
        result=result * i;
        i++;
    }
    while(i<=N);
    printf("从1乘到%d的结果是%d.\n",N,result);
    return 0;
}