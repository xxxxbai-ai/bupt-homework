#include <graphics.h>
#include <math.h>
#include "menu.h"
#include "draw.h"
#include "file.h"

int drawingMethod = 1; // 1=鼠标绘制，2=输入坐标（默认鼠标）

/**
 * @brief 让用户选择绘制方式
 */
void chooseDrawingMethod()
{
    char method[10];

    // 清空提示区域
    setfillcolor(LIGHTBLUE);
    bar(20, WINDOW_HEIGHT - 120, MENU_WIDTH - 20, WINDOW_HEIGHT - 60);

    // 显示选择提示
    outtextxy(20, WINDOW_HEIGHT - 120, "Choose drawing method:");
    outtextxy(20, WINDOW_HEIGHT - 100, "1. Mouse drawing");
    outtextxy(20, WINDOW_HEIGHT - 80, "2. Input coordinates");
    outtextxy(20, WINDOW_HEIGHT - 60, "Press 1 or 2");

    // 等待用户选择
    bool chosen = false;
    while (!chosen)
    {
        if (kbhit())
        {
            char ch = ege::getch();
            if (ch == '1')
            {
                drawingMethod = 1;
                outtextxy(20, WINDOW_HEIGHT - 40, "Mouse mode selected!");
                chosen = true;
            }
            else if (ch == '2')
            {
                drawingMethod = 2;
                outtextxy(20, WINDOW_HEIGHT - 40, "Input mode selected!");
                chosen = true;
            }
        }
        delay_ms(50);
    }

    delay_ms(1000);

    // 清空选择提示
    setfillcolor(LIGHTBLUE);
    bar(20, WINDOW_HEIGHT - 120, MENU_WIDTH - 20, WINDOW_HEIGHT - 20);
}

void redrawMenuArea()
{
    // 绘制菜单背景
    setfillcolor(LIGHTBLUE);
    bar(0, 0, MENU_WIDTH, WINDOW_HEIGHT);

    // 绘制菜单文字
    outtextxy(20, 20, "Welcome to the Drawing Board.");
    outtextxy(20, 40, "Press 'm' to choose drawing method");
    outtextxy(20, 60, "1. Draw lines");
    outtextxy(20, 80, "2. Draw dots");
    outtextxy(20, 100, "3. Draw circles");
    outtextxy(20, 120, "4. Free drawing");
    outtextxy(20, 140, "5. Clear screen");
    outtextxy(20, 160, "6. Draw polygons");
    outtextxy(20, 180, "7. Redraw");
    outtextxy(20, 200, "8. Undo");
    outtextxy(20, 220, "a. Search");
    outtextxy(20, 240, "s. Save to file");
    outtextxy(20, 260, "l. Load from file");
    outtextxy(20, 280, "i. Show info (pointer)");
    outtextxy(20, 300, "0. Exit");
}
/**
 * @brief 绘图菜单界面
 * @param fileReadSuccess 文件读取状态标志
 *
 * 提供绘图功能选择菜单，包括线条、点、图形、自由绘制等选项，
 * 根据文件读取状态决定是否显示重画功能
 */

void drawMenu(bool fileReadSuccess)
{

    redrawAllGraphics();
    redrawMenuArea();

    setfillcolor(LIGHTBLUE);
    bar(0, 0, MENU_WIDTH, WINDOW_HEIGHT);

    setfillcolor(WHITE);
    bar(CANVAS_X, 0, WINDOW_WIDTH, 30);

    settextcolor(DARKGRAY);
    outtextxy(CANVAS_X + 10, 10, "Drawing Area - Click to draw");
    settextcolor(BLACK);

    outtextxy(20, 20, "Welcome to the Drawing Board.");
    outtextxy(20, 40, "Press 'm' to choose drawing method");
    outtextxy(20, 60, "1. Draw lines");
    outtextxy(20, 80, "2. Draw dots");
    outtextxy(20, 100, "3. Draw circles");
    outtextxy(20, 120, "4. Free drawing");
    outtextxy(20, 140, "5. Clear screen");
    outtextxy(20, 160, "6. Draw polygons");
    outtextxy(20, 180, "7. Redraw");
    outtextxy(20, 200, "8. Undo");
    outtextxy(20, 220, "a. Search");
    outtextxy(20, 240, "s. Save to file");
    outtextxy(20, 260, "l. Load from file");
    outtextxy(20, 280, "i. Show info (pointer)");
    outtextxy(20, 300, "0. Exit");

    /// 显示当前模式
    if (drawingMethod == 1)
    {
        outtextxy(20, 260, "Current: Mouse mode");
    }
    else
    {
        outtextxy(20, 260, "Current: Input mode");
    }

    outtextxy(20, WINDOW_HEIGHT - 40, "Press option number");

    bool exitModule = false;
    while (!exitModule)
    {
        if (kbhit())
        {
            char choice = ege::getch();

            if (choice == 'm' || choice == 'M')
            {
                chooseDrawingMethod();
                /// 刷新菜单显示当前模式
                setfillcolor(LIGHTBLUE);
                bar(20, 260, MENU_WIDTH - 20, 280);
                if (drawingMethod == 1)
                {
                    outtextxy(20, 260, "Current: Mouse mode");
                }
                else
                {
                    outtextxy(20, 260, "Current: Input mode");
                }
                continue;
            }

            switch (choice)
            {
            case '1':
            { /// 画线
                if (drawingMethod == 1)
                {
                    drawLine(); // 修改这里：调用画线函数
                }
                else
                {
                    drawLineInput();
                    redrawAllGraphics();
                }
                break;
            }
            case '2':
            { /// 画点
                if (drawingMethod == 1)
                {
                    drawDot(); // 修改这里：调用画点函数
                }
                else
                {
                    drawDotInput();
                    redrawAllGraphics();
                }
                break;
            }

            case '3':
            { /// 画圆
                if (drawingMethod == 1)
                {
                    drawCircle(); // 修改这里：调用画圆函数
                }
                else
                {
                    drawCircleInput();
                    redrawAllGraphics();
                }
                break;
            }

            case '4':
            {                  /// 自由绘制
                freeDrawing(); // 修改这里：调用自由绘制函数
                break;
            }

            case '5':
            { /// 清屏
                setfillcolor(WHITE);
                bar(CANVAS_X, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
                break;
            }
            case '6':
            { /// 画多边形
                if (drawingMethod == 1)
                {
                    drawPolygonWithMouse();
                }
                else
                {
                    drawPolygon();
                    redrawAllGraphics();
                }
                break;
            }
            case '0':
            {
                exitModule = true;
                break;
            }
            case '8':
            {
                globalDrawState.undo();
                redrawAllGraphics();
                break;
            }
            case '7':
            {
                if (fileReadSuccess)
                {
                    if (globalDrawState.redoWithCheck(fileReadSuccess))
                    {
                        redrawAllGraphics();
                    }
                }
                else
                {
                    outtextxy(100, 100, "Cannot redo: file not read");
                    delay_ms(1000);
                }
                break;
            }
            case 'a':
            {
                searchGraphics();
                break;
            }

            case 's':
            {
                // char filenameSave[100];
                // strcpy(filenameSave, "drawing.txt");

                // int result = inputbox_getline("Save File",
                //                               "Enter filename to save:",
                //                               filenameSave,
                //                               sizeof(filenameSave));
                // if (result == 1)
                // {
                //     saveToFile(filenameSave, &globalDrawState);
                // }
                // break;
                setfillcolor(LIGHTBLUE);
                bar(20, WINDOW_HEIGHT - 200, MENU_WIDTH - 20, WINDOW_HEIGHT - 50);
                outtextxy(20, WINDOW_HEIGHT - 200, "Enter filename to save:");
                outtextxy(20, WINDOW_HEIGHT - 180, "Default: drawing.txt");
                outtextxy(20, WINDOW_HEIGHT - 160, "Press Enter to confirm");

                // 获取输入
                char filename[100];
                strcpy(filename, "drawing.txt");

                // 等待键盘输入
                bool entering = true;
                int pos = strlen(filename);

                while (entering)
                {
                    // 显示当前输入
                    setfillcolor(WHITE);
                    bar(20, WINDOW_HEIGHT - 140, MENU_WIDTH - 20, WINDOW_HEIGHT - 120);
                    outtextxy(20, WINDOW_HEIGHT - 140, filename);

                    if (kbhit())
                    {
                        int ch = ege::getch();

                        if (ch == '\r' || ch == '\n')
                        { // 回车确认
                            entering = false;
                        }
                        else if (ch == 8 && pos > 0)
                        { // 退格键
                            filename[--pos] = '\0';
                        }
                        else if (ch >= 32 && ch <= 126 && pos < 99)
                        { // 可打印字符
                            filename[pos++] = ch;
                            filename[pos] = '\0';
                        }
                    }
                    delay_ms(50);
                }

                // 清空提示区域
                setfillcolor(LIGHTBLUE);
                bar(20, WINDOW_HEIGHT - 200, MENU_WIDTH - 20, WINDOW_HEIGHT - 50);

                // 保存文件
                saveToFile(filename, &globalDrawState);
                break;
            }

            case 'l':
            {
                // char filename[100];
                // strcpy(filename, "drawing.txt");
                // int resultL = inputbox_getline("Load File",
                //                                "Enter the filename to load:",
                //                                filename,
                //                                sizeof(filename));
                // if (resultL == 1)
                // {
                //     if (loadFromFile(filename, &globalDrawState))
                //     {
                //         fileReadSuccess = true;
                //     }
                // }
                // break;
                // 显示提示
                setfillcolor(LIGHTBLUE);
                bar(20, WINDOW_HEIGHT - 150, MENU_WIDTH - 20, WINDOW_HEIGHT - 50);
                outtextxy(20, WINDOW_HEIGHT - 150, "Load filename:");
                outtextxy(20, WINDOW_HEIGHT - 130, "Press Enter to confirm");

                // 获取文件名
                char filename[100] = "drawing.txt";
                bool inputDone = false;
                int pos = strlen(filename);

                while (!inputDone)
                {
                    // 显示输入框
                    setfillcolor(WHITE);
                    bar(20, WINDOW_HEIGHT - 100, MENU_WIDTH - 20, WINDOW_HEIGHT - 80);
                    outtextxy(20, WINDOW_HEIGHT - 100, filename);

                    if (kbhit())
                    {
                        int ch = ege::getch();

                        if (ch == '\r' || ch == '\n')
                        { // 回车
                            inputDone = true;

                            // 清空输入区域
                            setfillcolor(LIGHTBLUE);
                            bar(20, WINDOW_HEIGHT - 150, MENU_WIDTH - 20, WINDOW_HEIGHT - 50);

                            // 显示加载中
                            outtextxy(20, WINDOW_HEIGHT - 60, "Loading...");
                            delay_ms(500);

                            // 加载文件
                            if (loadFromFile(filename, &globalDrawState))
                            {
                                fileReadSuccess = true;

                                // 重要：重新绘制菜单区域！
                                redrawMenuArea();

                                // 显示成功提示（短暂）
                                outtextxy(20, WINDOW_HEIGHT - 40, "Loaded!");
                                delay_ms(1000);

                                // 清空提示
                                setfillcolor(LIGHTBLUE);
                                bar(20, WINDOW_HEIGHT - 60, MENU_WIDTH - 20, WINDOW_HEIGHT - 20);
                            }
                        }
                        else if (ch == 27)
                        { // ESC取消
                            inputDone = true;
                            setfillcolor(LIGHTBLUE);
                            bar(20, WINDOW_HEIGHT - 150, MENU_WIDTH - 20, WINDOW_HEIGHT - 50);
                        }
                        else if (ch == 8 && pos > 0)
                        { // 退格
                            filename[--pos] = '\0';
                        }
                        else if (ch >= 32 && ch <= 126 && pos < 99)
                        {
                            filename[pos++] = ch;
                            filename[pos] = '\0';
                        }
                    }
                    delay_ms(50);
                }
                break;
            }
            }

            delay_ms(50);
        }
    }
}