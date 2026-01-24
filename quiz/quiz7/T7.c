#include<stdio.h>

typedef enum{
    MONDAY,
    TUSEDAY,
    WEDSDAY,
    THRUSDAY,
    FRIDAY,
    SATUADAY,
    SUNDAY
}WeekDay;

int main(){
    WeekDay today = WEDSDAY;
    switch (today)
    {
        case MONDAY:
            printf("Today is Monday.");
            break;
        case TUSEDAY:
            printf("Today is Tuesday.");
            break;
        case WEDSDAY:
            printf("Today is Wedsday.");
            break;
        case THRUSDAY:
            printf("Today is Thusday.");
            break;
        case FRIDAY:
            printf("Today is Friday.");
            break;
        case SATUADAY:
            printf("Today is Saturday.");
            break;
        case SUNDAY:
            printf("Today is Sunday.");
            break;
        default:
            break;
    }
    return 0;

}