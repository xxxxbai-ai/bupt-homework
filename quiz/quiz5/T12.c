/*12.Write a function letterCount() to count the number of letters in a string. 
**Call the function in main() to count letters in "Hello World".
**/
#include<stdio.h>
#include<ctype.h>
/**
 * @brief此函数用来判断一串字符中有几个字母
 */
int letterCount(char str[]){
    int i=0;
    int count=0;
    //记录合法数字数量
    while(str[i] != '\0'){
        if(isalpha(str[i])){
            count++;
        }
        i++;
    }
    return count;
}
int main(){
    char str[] = "Hello World";
    int result =letterCount(str);
    printf("共有%d个字母",result);
    return 0;

}