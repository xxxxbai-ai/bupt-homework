#include <stdio.h>
#include <string.h>
int main()
{
    char s1[] = "Abc";
    char s2[] = "abc";
    printf("%d", strcmp(s1, s2));
    return 0;
}