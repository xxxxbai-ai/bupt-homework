#include<stdio.h>
int main(){
    int a , b;
    printf("请输入第一个整数a:\n");
    printf("请输入第二个整数b:\n");
    scanf("%d %d",&a,&b);

    printf("和:%d\n", a+b);
    printf("差:%d\n", a-b);
    printf("积:%d\n", a*b);
    if(b==0)
        printf("b!=0");
    else{
        printf("取余:%d\n", a%b);
        printf("商:%f",(float)a/b);
    }    

    return 0;
}