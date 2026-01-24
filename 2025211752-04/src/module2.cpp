
#include<graphics.h>
#include<conio.h>
#include<cmath>
#include<vector>
#include<string.h>
#include "menu.h"
#include "module2.h"

/**
 * @brief 模块2函数 - 绘图板主菜单
 * @param fileReadSuccess 文件读取状态标志
 * 
 * 提供绘图板主要功能菜单，包括清屏、绘图和退出选项，
 * 根据文件读取状态决定是否显示重画功能
 */

void module2(bool fileReadSuccess){
    int choice;  
    while(true){ 
        cleardevice();  /// 每次循环开始清屏
        outtextxy(50,50,"Welcome to the Whight Drawing Board.");
        outtextxy(50,80,"Please select the operation you want to perform according to the menu.");
        outtextxy(50,120,"1.Clear the screen");
        outtextxy(50,150,"2.Draw");
        outtextxy(50,180,"3.Exit");
        outtextxy(50,220,"Please enter the numeric code before the option.");
        
        choice = ege::getch();
        switch (choice){
            case '1':
                cleardevice();
                delay_ms(100);
                break;
            case '2':
                drawMenu(fileReadSuccess);/// 进入绘画菜单
                break;
            case '3':
                closegraph();
                return;
            default:
                outtextxy(50, 280, "Invalid option.");/// 提示输入不正确
                delay_ms(1000);
                break;
        }
    }
}