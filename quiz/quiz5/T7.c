//7.	Write a function isPrime() to determine if a number is prime.
 //Call the function in main() to check if 101 is prime.

#include <stdio.h>
int isPrime(int N){
    for(int i=1;i>1 && i<=N;i++){
        if(N % i==0){
            return 0;
        }}

    return 1;
}
int main(){
    int num=101;
    if (isPrime(num)) {
        printf("%d 是质数。\n", num);
    } else {
        printf("%d 不是质数。\n", num);
    }
    return 0;
}