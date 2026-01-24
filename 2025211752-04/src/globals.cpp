#include "menu.h"
#include "draw.h"

/// 定义全局变量（只在这里定义一次，否则会报错）
int currentTool = 0;
Point startPoint;
Point currentPoint;
int MENU_WIDTH = 100;
int CANVAS_X = MENU_WIDTH;
int WINDOW_WIDTH = 800;
int WINDOW_HEIGHT = 600;
drawState globalDrawState;