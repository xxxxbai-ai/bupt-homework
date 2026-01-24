/*11.Write a recursive function factorial to calculate the factorial of a number. 
**Call the function in main() to calculate the factorial of 5.
**/
#include<stdio.h>
int factorial(int n){
    if(n<0){
        printf("请输入正确的数字!!");
        return 0;
    }
    if(n==0||n==1){
      return 1;
    }
    return n*factorial(n-1);
}
int main(){
    printf("factorial:%d",factorial(5));
    return 0;
}
