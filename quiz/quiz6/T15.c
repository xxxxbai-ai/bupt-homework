#include<stdio.h>
#include<string.h>
int main(){
    char arr[1000];
    char oldChar;
    char newChar;
    printf("请输入一串字符串:\n");
    fgets(arr, sizeof(arr), stdin);
    arr[strcspn(arr,"\n")] = '\0';
    printf("请输入要被替换的字符:\n");

    scanf(" %c", &oldChar);
        printf("请输入替换的字符:\n");

    scanf(" %c", &newChar);
    for (int i = 0 ; arr[i] != '\0'; i++)
    {

        if (arr[i] == oldChar)
        {
            arr[i]  == newChar;
        };

    }
    printf("替换后的结果是:\n%s\n", arr);
    return 0;
}