#include <stdio.h>
int main(){
    int N, result=1, i=1; 
    printf("输入一个正整数N:");
    scanf("%d", &N);

    while (i<=N) {  
        result=result * i;
        i++;
   }
    printf("从1乘到%d的总和是%d.\n",N,result);
    return 0;
}