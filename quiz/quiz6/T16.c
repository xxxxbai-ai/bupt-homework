#include<stdio.h>
#include<string.h>
#include<ctype.h>
void capitalize(char arr[], size_t size){
    printf("请输入一个字符串:\n");
    fgets(arr, size, stdin);
    arr[strcspn(arr,"\n")] = '\0';
    for (int i = 0; arr[i] != '\0'; i++)
    {
        if (islower(arr[i]))
        {
            arr[i] = toupper(arr[i]);
        }
    }
    printf("替换后的字符串是:%s\n", arr);
}
int main(){
    char arr[10000];
    capitalize(arr, sizeof(arr));
    return 0;
}