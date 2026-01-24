#include<stdio.h>
#include<windows.h>
// 定义 Sleep 函数，根据平台来使用不同的延时方法
#ifdef _WIN32
void sleep_us(unsigned int microseconds) {
    Sleep(microseconds / 1000);  // Windows 的 Sleep 以毫秒为单位
}
#else
#include <unistd.h>
void sleep_us(unsigned int microseconds) {
    usleep(microseconds);  // Linux 的 usleep 以微秒为单位
}
#endif

typedef enum TrafficLightColor
{
    RED,
    YELLOW,
    GREEN
}TrafficLightColor;

void changeTrafficLightColor (TrafficLightColor color, int duration)
{
    switch (color)
    {
    case RED:
        printf("Traffic Light is RED for %d seconds", duration);
        break;
    case YELLOW:
        printf("Traffic Light is YELLOW for %d seconds", duration);
        break;
    case GREEN:
        printf("Traffic Light is GREEN for %d seconds", duration);
        break;

    default:
        break;
    }
    sleep_us(duration * 1000000);
}

int main(){
    while (1)
    {
        changeTrafficLightColor(RED, 3);
        changeTrafficLightColor(YELLOW, 5);
        changeTrafficLightColor(GREEN, 2);
    }
    return 0;
}