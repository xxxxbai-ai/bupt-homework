#include <stdio.h>
#include <stdbool.h>

// 检查数字是否包含 3 或 7
bool isValid(int num) {
    while (num > 0) {
        int digit = num % 10;//获取当前数字最后一位
        if (digit == 3 || digit == 7) {
            return false;
        }
        num /= 10;//去掉当前数字最后一位
    }
    return true;
}

int main() {
    int X, Y;
    printf("请输入两个正整数X,Y(不包含3、7且小于10^9):");
    scanf("%d %d", &X, &Y);

    int count = 0;//记录合法数字数量
    for (int num = X; num <= Y; num++) {
        if (isValid(num)) {
            count++;
        }
    }

    printf("%d\n", count);
    return 0;
}


