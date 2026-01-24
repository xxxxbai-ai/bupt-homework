/**
 * 8. 基于测验 7，定义一个日期结构体，
 * 该结构体包含四个成员变量：年、月、日和星期，
 * 其数据类型分别为整数、整数、整数和 WeekDay。
 * 将当前日期存储在一个日期结构体变量中，然后输出该日期。

 */
#include<stdio.h>

typedef enum{
    MONDAY,
    TUESDAY,
    WEDNESDAY,
    THURSDAY,
    FRIDAY,
    SATURDAY,
    SUNDAY
}WeekDay;


typedef struct
{
    int year;
    int month;
    int day;
    WeekDay week;
}Date;

int main(){
    Date today = {2025,11,18,TUESDAY};
    printf("Today is %d-%02d-%02d\n",today.year, today.month, today.day);
    switch(today.week) 
    {
        case MONDAY:    printf("Monday\n"); break;
        case TUESDAY:   printf("Tuesday\n"); break; // 注意拼写
        case WEDNESDAY: printf("Wednesday\n"); break;
        case THURSDAY:  printf("Thursday\n"); break;
        case FRIDAY:    printf("Friday\n"); break;
        case SATURDAY:  printf("Saturday\n"); break;
        case SUNDAY:    printf("Sunday\n"); break;
        default:        printf("Unknown day\n");
    }

}