
#pragma once
#include "draw.h"

// 使用 extern 声明全局变量
extern int currentTool;
extern Point startPoint;
extern Point currentPoint;
extern int MENU_WIDTH;
extern int CANVAS_X;
extern int WINDOW_WIDTH;
extern int WINDOW_HEIGHT;
extern drawState globalDrawState;

void drawPolygon();
void searchGraphics();

void drawMenu(bool fileReadSuccess = false);