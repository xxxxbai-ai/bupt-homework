/**Write a function int wordCount(char* s)
 * to count the number of words in a string.
 *  Assuming the words are delimited by one or more space character.
 *  */
#include <stdio.h>
#include <stdlib.h>

#define IN 1
#define OUT 0

int wordCount(char *s)
{
    int count = 0;
    int state = OUT;
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (s[i] == ' ')
        {
            state = OUT;
        }
        else
        {
            if (state == OUT)
            {
                state = IN;
                count++;
            }
        }
    }
    return count;
}
int main()
{
    char arr[1000];
    printf("请输入一串字符串");
    if (fgets(arr, sizeof(arr), stdin) == NULL)
    {
        printf("读取输入错误。\n");
        return 1;
    }

    size_t len = strlen(arr);
    // 检查数组是否非空，且最后一个字符是换行符
    if (len > 0 && arr[len - 1] == '\n')
    {
        arr[len - 1] = '\0'; // 将换行符替换为字符串结束符
    }
    int result = wordCount(arr);
    printf("%d", result);
    return 0;
}