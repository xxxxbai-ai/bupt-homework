#include<stdio.h>
int main(){
    char str[1000];
    printf("请输入一串字符串:\n");
    scanf("%s", str);
    int length = 0;
    while (str[length] != '\0')
    {
        length++;
    }
    printf("字符串的长度是%d", length);
    return 0;
}