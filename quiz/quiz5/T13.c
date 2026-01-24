/*13.Write a function equalString() to check if two strings are equal. 
**Call the function in main() to check if "abc" and "abc" are equal.*/

#include<stdio.h> 
int equalString(char sqr1[],char sqr2[],int size){
    for(int i=0;i< size;i++){
        if(sqr1[i] != sqr2[i]){
            return 0;
        }}
        
    return 1;}
int main(){
    char sqr1[] = "abc";
    char sqr2[] = "abc";
    if(equalString(sqr1,sqr2,3)){
        printf("相等");
    }else{
        printf("不相等");
    }
    return 0;
}