/**
 * 19. 统计字符串中数字出现的次数，以及字符 'e' 和 'g' 之间的字符数量。
 * 输入格式：输入为一行字符串。
 * 输出格式：输出两个用空格分隔的数字。第一个数字是所有数字的数量，第二个数字是两个字符 'e' 和 'g' 之间的字符数量。
 *  如果有多个 'e'-'g' 对，则输出间隔最大的那一对对应的数量。
 * 示例输入：ee1g
 *  示例输出：1 2
 * 数据规模与约定：输入字符串仅由大小写字母、数字和空格组成。
 * 空格也计为一个字符。字符串的总长度不能超过 3000 个字符。

 */
#include<stdio.h>
#include<ctype.h>
int main(){
    char input[3000];
    printf("请输入一个字符串(不超过3000个字符):\n");
    fgets (input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;
        int maxInterval = 0;
        int digitSum = 0;
    for (int i = 0; input[i] != '\0'; i++)
    { 
        if (isdigit(input[i]))
        {
            digitSum++;
        }
    }
    for (int i = 0; input[i] != '\0'; i++)
    {
        if ( input[i] == 'e')
        {
            for (int j = i + 1; input[j] != '\0'; j++)
            {
                if (input[j] == 'g')
                {
                    int interval = j - i;
                    if (interval > maxInterval)
                    {
                        maxInterval = interval;
                    }
                    break;
                }
            }
        }
    }
    printf("数字总数是:%d e-g最大间隔是:%d\n", digitSum, maxInterval);
    return 0;
}