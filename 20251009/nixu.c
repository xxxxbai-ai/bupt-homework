#include<stdio.h>
int main(){
    int num;
    for(num=100;num<=999;num++){
        int a= num / 100;
        int b= (num /10)%10;
        int c= num%10;
        printf("%d %d %d\n",c,b,a);

    }
    return 0;
}