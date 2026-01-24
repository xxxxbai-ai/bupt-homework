/**
 * 在一个已排序的一维数组中，编写一个程序来查找并返回指定元素的位置。
 */
#include<stdio.h>

int searchelement(double str[], int size, double target){
    int low = 0;
    int high = size - 1;
    int mid = (low + high) / 2;
    while (low <= high)
    {
        if (target = str[mid])
        {
            return mid;
        }else if (target > str[mid])
        {
            low = mid + 1;
        }else
        {
            high = mid - 1;
        }
    }
    return -1;
}
int main(){
    double str[] = {1.1, 2, 3, 6, 2.5};
    double target = 1.1;
    int result = searchelement(str, 5, 2.5);
    if (result != -1)
    {
        printf("该元素的位置的%d", result);
    }else{
        printf("该元素不属于此数组");
    }
    return 0;
}