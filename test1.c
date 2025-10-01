#include <stdio.h>
int main(){
    int N,  result = 1;
    printf("输入 N:");
    scanf("%d", &N);    
    for(int i=1;i<=N;i++){
       
        result = result * i;
    }
    printf("从1乘到%d的结果是%d .\n",N,result);    
    return 0;
}
