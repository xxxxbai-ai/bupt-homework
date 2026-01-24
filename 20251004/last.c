#include<stdio.h>
int main(){
    int N;
    printf("请输入一个整数N:（以十六进制）");
    scanf("%X",&N);
    int Highbites=N >> 16;
    int Lowbites=N & 0xFFFF;

    printf("整数:%X\n",N);
    printf("Highbites:%X\n",Highbites);
    printf("Lowbites:%X\n",Lowbites);

    return 0;


}