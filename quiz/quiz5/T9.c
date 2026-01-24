/*9.Define a global variable sum, write function increment() to add 1 to it, 
**and function getSum() to return the value of sum. 
**Call the functions in main() to verify.
**/
#include<stdio.h>
double sum=0;
//定义全局变量
void increment();
double getSum();
int main(){
    printf("初始值:%f:\n",getSum());
    increment();
    printf("结果是:%f\n",getSum());
    return 0;
}
/*
**@brief此函数会让全局变量sum+1
**/
void increment(){
    sum +=1;
}
/*
**@brief此函数会返回sum
**/
double getSum(){
    return sum;
}