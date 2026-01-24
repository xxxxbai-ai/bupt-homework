/*8.Write a function circle() to calculate the circumference and area of a circle.
 *Call separate functions to calculate circumference and area within circle(). 
 *Call circle() in main() to output the circumference and area of a circle with radius 5.
 */
#include<stdio.h>
 /*
 **@brief这是一个用来大致求圆周长和面积的函数
 **用户可以通过输入半径求出
 */
void circle(double radius){
    double circumference,area;
    const double PI=3.1415926;
    //定义一个常量Π
    if(radius>0){
        area= PI * radius * radius;
        //计算圆的面积
        circumference= 2 * PI * radius;
        //计算圆的周长
        printf("圆的面积是%f\n",area);
        printf("圆的面积是%f\n",circumference);
    }else{
        printf("请输入正确的半径!");
    }
}
int main(){
    circle(5);
    return 0;
}