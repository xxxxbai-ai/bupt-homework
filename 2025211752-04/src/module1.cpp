
#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <vector>
#include "module1.h"
#include "module2.h"
#include "file.h"
#include "menu.h"

extern drawState globalDrawState; // 声明全局变量

bool simpleInputDialog(const char *prompt, char *buffer, int bufferSize, const char *defaultValue = "")
{
    // 保存背景
    setfillcolor(CADETBLUE);
    bar(50, 200, 750, 400);

    // 显示提示
    outtextxy(50, 200, prompt);
    outtextxy(50, 220, "Type filename, press Enter to confirm");
    outtextxy(50, 240, "Press ESC to cancel");

    // 设置默认值
    strncpy(buffer, defaultValue, bufferSize - 1);
    buffer[bufferSize - 1] = '\0';
    int pos = strlen(buffer);
    bool finished = false;
    bool cancelled = false;

    while (!finished)
    {
        // 显示当前输入
        setfillcolor(WHITE);
        bar(50, 280, 750, 300);
        outtextxy(50, 280, buffer);

        // 显示光标
        static int cursorBlink = 0;
        cursorBlink = (cursorBlink + 1) % 20;
        if (cursorBlink < 10)
        {
            char cursor[2] = "_";
            outtextxy(50 + textwidth(buffer), 280, cursor);
        }

        if (kbhit())
        {
            int ch = ege::getch();

            switch (ch)
            {
            case '\r': // 回车
            case '\n':
                finished = true;
                break;

            case 27: // Esc
                finished = true;
                cancelled = true;
                break;

            case 8: // 退格
                if (pos > 0)
                {
                    buffer[--pos] = '\0';
                }
                break;

            default: // 普通字符
                if (ch >= 32 && ch <= 126 && pos < bufferSize - 1)
                {
                    buffer[pos++] = ch;
                    buffer[pos] = '\0';
                }
                break;
            }
        }

        delay_ms(50);
    }

    // 恢复背景
    setfillcolor(CADETBLUE);
    bar(50, 200, 750, 400);

    return !cancelled && buffer[0] != '\0';
}

/**
 * @brief 用来读取文件
 * @return 文件是否读取成功
 * */

// bool readFile()
// {
//     setbkcolor(WHITE);
//     cleardevice();

//     char filename[100];
//     strcmp(filename, "drawing.txt");

//     int result = inputbox_getline("Load File",
//                                   "Enter filename to load(default:drawing.txt",
//                                   filename,
//                                   sizeof(filename));

//     if (result != 1)
//     {
//         outtextxy(100, 100, "Load cancelled!");
//         delay_ms(1000);
//         return false;
//     }

//     bool success = loadFromFile(filename, &globalDrawState);
//     if (success)
//     {
//         outtextxy(100, 100, "File loaded successfully!");
//         delay_ms(1000);

//         // 重绘画板
//         redrawAllGraphics();

//         // 显示加载的图形数量
//         char msg[100];
//         sprintf(msg, "Loaded %zu shapes", globalDrawState.history.size());
//         outtextxy(100, 130, msg);
//         delay_ms(1500);
//     }
//     else
//     {
//         outtextxy(100, 100, "Failed to load file!");
//         delay_ms(1000);
//     }

//     return success;
// }

bool readFile()
{
    setbkcolor(CADETBLUE);
    cleardevice();

    outtextxy(50, 100, "Load drawing from file");
    outtextxy(50, 130, "Enter the filename to load:");

    char filename[100];

    // 使用我们自己的输入对话框
    if (!simpleInputDialog("Enter filename to LOAD:", filename, sizeof(filename), "drawing.txt"))
    {
        outtextxy(50, 350, "Load cancelled!");
        delay_ms(1500);
        return false;
    }

    // 显示正在加载
    outtextxy(50, 350, "Loading... Please wait...");
    delay_ms(500);

    // 调用文件读取函数
    bool success = loadFromFile(filename, &globalDrawState);

    if (success)
    {
        // 显示成功信息
        setfillcolor(CADETBLUE);
        bar(50, 350, 750, 450);

        outtextxy(50, 350, "File loaded successfully!");

        char msg[100];
        sprintf(msg, "Loaded %zu shapes", globalDrawState.history.size());
        outtextxy(50, 370, msg);

        // 显示已重绘画板
        outtextxy(50, 390, "Drawing board has been restored.");

        delay_ms(2000);
    }
    else
    {
        // 显示失败信息
        setfillcolor(CADETBLUE);
        bar(50, 350, 750, 450);

        outtextxy(50, 350, "Failed to load file!");
        outtextxy(50, 370, "Possible reasons:");
        outtextxy(50, 390, "1. File does not exist");
        outtextxy(50, 410, "2. Wrong filename or path");
        outtextxy(50, 430, "3. File format is incorrect");

        delay_ms(3000);
    }

    return success;
}
// void module1()
// {
//     int choice;
//     setbkcolor(CADETBLUE);
//     cleardevice();

//     outtextxy(50, 50, "Welcome to the Whight Drawing Board.");
//     outtextxy(50, 80, "Please select the operation you want to perform according to the menu.");
//     outtextxy(50, 120, "1.Read a file.");
//     outtextxy(50, 150, "2.Don't read a file.");
//     outtextxy(50, 200, "Please enter the numeric code before the option.");

//     choice = ege::getch();
//     bool fileReadSuccess = false;

//     if (choice == '1')
//     {
//         outtextxy(200, 100, "Read");
//         delay_ms(500);
//         fileReadSuccess = readFile();
//     }
//     else
//     {
//         outtextxy(200, 100, "Not read");
//         delay_ms(500);
//     }
//     cleardevice();
//     delay_ms(10);
//     // 直接调用 module2 并传递文件读取状态
//     module2(fileReadSuccess);
// }
// void module1()
// {
//     int choice;
//     setbkcolor(CADETBLUE);
//     cleardevice();

//     // 显示菜单
//     outtextxy(50, 50, "Welcome to the White Drawing Board.");
//     outtextxy(50, 80, "Please select the operation you want to perform according to the menu.");

//     // 绘制菜单框
//     setfillcolor(LIGHTBLUE);
//     bar(50, 120, 750, 250);

//     setcolor(DARKBLUE);
//     rectangle(50, 120, 750, 250);

//     setcolor(BLACK);
//     outtextxy(60, 130, "1. Load existing drawing from file");
//     outtextxy(60, 160, "2. Start a new drawing (no file)");
//     outtextxy(60, 190, "3. View help information");

//     outtextxy(50, 280, "Please enter the numeric code before the option.");
//     outtextxy(50, 300, "Press 1, 2 or 3");

//     bool validChoice = false;
//     bool fileReadSuccess = false;

//     while (!validChoice)
//     {
//         if (kbhit())
//         {
//             choice = ege::getch();

//             switch (choice)
//             {
//             case '1':
//                 validChoice = true;
//                 fileReadSuccess = readFile(); // 调用真正的读取函数
//                 break;

//             case '2':
//                 validChoice = true;
//                 // 显示提示
//                 setfillcolor(CADETBLUE);
//                 bar(50, 350, 750, 450);
//                 outtextxy(50, 350, "Starting new drawing...");
//                 delay_ms(1000);
//                 fileReadSuccess = false;
//                 break;

//             case '3':
//                 // 显示帮助信息
//                 setfillcolor(CADETBLUE);
//                 bar(50, 350, 750, 500);
//                 outtextxy(50, 350, "Help Information:");
//                 outtextxy(50, 370, "- Option 1: Load a previously saved drawing");
//                 outtextxy(50, 390, "- Option 2: Start fresh with empty drawing board");
//                 outtextxy(50, 410, "- Supported files: .txt files saved by this program");
//                 outtextxy(50, 430, "- Sample file: drawing.txt (auto-created when saving)");
//                 outtextxy(50, 450, "Press 1 or 2 to continue...");
//                 break;

//             default:
//                 // 无效输入提示
//                 setfillcolor(CADETBLUE);
//                 bar(50, 350, 750, 380);
//                 outtextxy(50, 350, "Invalid choice! Please press 1, 2 or 3.");
//                 delay_ms(1000);
//                 setfillcolor(CADETBLUE);
//                 bar(50, 350, 750, 380);
//                 break;
//             }
//         }
//         delay_ms(50);
//     }

//     // 清理屏幕，进入下一个模块
//     cleardevice();
//     delay_ms(100);
//     module2(fileReadSuccess);
// }
void module1()
{
    setbkcolor(CADETBLUE);
    cleardevice();

    outtextxy(50, 50, "White Drawing Board");
    outtextxy(50, 100, "1. Load file and start drawing");
    outtextxy(50, 130, "2. Start new drawing");
    outtextxy(50, 180, "Enter 1 or 2");

    bool fileReadSuccess = false;
    bool chosen = false;

    while (!chosen)
    {
        if (kbhit())
        {
            char choice = ege::getch();

            if (choice == '1')
            {
                fileReadSuccess = readFile();
                chosen = true;

                // 读取文件后，跳过module2，直接进入绘图菜单！
                cleardevice();
                drawMenu(fileReadSuccess); // 直接进入绘图菜单
                return;                    // 直接返回，不进入module2
            }
            else if (choice == '2')
            {
                fileReadSuccess = false;
                chosen = true;
            }
        }
        delay_ms(50);
    }

    // 只有选择2（新建）才进入module2
    module2(fileReadSuccess);
}