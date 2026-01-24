/**
 * @author 白天娇2025211752
 * @date 2025-11-24
 * @details 此为画板程序中所有会调用到的画画函数
 * 即通过读取鼠标的即时位置并依据实现目标功能
 * @note 因为此画板程序使用EGE图形库，所以所有用到的getch()前都应加ege::
 * @version 3.0.8
 */
#include <graphics.h>
#include <math.h>
#include <cctype>
#include <iostream>
#include <stdlib.h>
#include <cstring>
#include <sstream>
#include "draw.h"
#include "menu.h"

extern drawState globalDrawState;
void drawPolygon();
bool parseCoordinates(const char *input, std::vector<Point> &points);
/**
 * @brief 绘制圆形的函数
 *
 * 该函数允许用户在右侧画板区域绘制圆形。用户首先点击设置圆心位置，
 * 然后再次点击设置圆的半径（圆心到该点的距离
 * 点击后会生成一个圆并存储到历史记录里
 *
 * @note 此函数使用全局绘图状态（globalDrawState存储绘图信息
 */
void drawCircle()
{
    drawOption op(MODE_CIRCLE, globalDrawState.currentColor);
    Point center;
    bool isDrawing = false;
    mouse_msg m; /// 定义鼠标消息结构体，用于获取鼠标事件信息

    while (true)
    {
        m = getmouse(); /// 获取最新的鼠标消息
        if (kbhit())
        {
            int key = ege::getch();
            if (key == '0')
            {
                return;
            }
        }
        /// 检测鼠标是否在绘画的规定区域内
        if (m.x < MENU_WIDTH)
        {
            continue;
        }

        if (m.is_left() && m.is_down())
        {
            if (!isDrawing)
            {
                center.x = m.x;
                center.y = m.y;
                isDrawing = true;
                op.points.push_back(center); /// 将圆心添加到点集
            }
            else
            {
                /// 计算圆的半径
                op.radius = static_cast<int>(sqrt(pow(m.x - center.x, 2) + pow(m.y - center.y, 2)));
                circle(center.x, center.y, op.radius); /// 画圆
                globalDrawState.history.push_back(op); /// 上传到全局历史记录
                return;
            }
        }
    }
}
/**
 * @brief 该函数用于在图形窗口中绘制直线
 * 此函数允许用户通过鼠标操作来确定直线的起点和终点，从而绘制一条直线
 * 用户可以通过按下 '0' 键来清空窗口并退出该函数返回菜单
 */

void drawLine()
{
    drawOption op;
    op.type = MODE_LINE;
    op.color = BLACK;
    bool isDrawing = false;
    Point startPoint;
    Point endPoint;
    mouse_msg m;

    while (true)
    {
        m = getmouse();
        if (kbhit())
        {
            int key = ege::getch();
            if (key == '0')
            {
                cleardevice();
                return;
            }
        }
        /// 检测鼠标是否在指定区域内
        if (m.x < MENU_WIDTH)
        {
            continue;
        }
        if (m.is_left() && m.is_down())
        {
            if (!isDrawing)
            {
                isDrawing = true;
                startPoint.x = m.x;
                startPoint.y = m.y;
                op.points.push_back(startPoint);
            }
            else
            {
                endPoint.x = m.x;
                endPoint.y = m.y;
                op.points.push_back(endPoint);
                setcolor(BLACK);
                line(startPoint.x, startPoint.y, endPoint.x, endPoint.y); /// 画出直线
                globalDrawState.history.push_back(op);                    /// 上传到历史记录
                return;
            }
        }
    }
}

/**
 * @brief 该函数用于在图形窗口中绘制点
 * 此函数允许用户通过鼠标操作来通过绘制小圆来画点
 * 用户可以通过按下 '0' 键来清空窗口并退出该函数返回菜单
 */

void drawDot()
{
    drawOption op;
    op.type = MODE_DOT; /// 设置操作类型为画点
    op.color = BLACK;   /// 设置当前颜色
    mouse_msg m;
    while (true)
    {
        mouse_msg m = getmouse();
        // 获取鼠标位置
        if (kbhit())
        {
            int key = ege::getch();
            if (key == '0')
            {
                return;
            }
        }
        if (m.x < MENU_WIDTH)
        {
            continue;
        }

        if (m.is_left() && m.is_down())
        {
            Point dot(m.x, m.y);
            setfillcolor(op.color);
            solidcircle(m.x, m.y, 3);

            /// 添加到绘图操作的点集
            op.points.push_back(dot);

            /// 添加到历史记录
            globalDrawState.history.push_back(op);

            /// 重置绘图操作（为下一个点做准备）
            op = drawOption();
            op.type = MODE_DOT;
            op.color = BLACK;
        }
    }
}
/**
 * @brief 该函数用于在图形窗口中自由绘制
 * 此函数允许用户通过鼠标操作来自由绘画
 * 用户可以通过按下 '0' 键来清空窗口并退出该函数返回菜单
 */
void freeDrawing()
{
    drawOption op;
    op.type = MODE_FREE; /// 设置操作类型为自由绘制
    op.color = BLACK;
    bool isDrawing = false; /// 标记是否正在绘制
    Point lastPoint;        /// 上一个点的坐标
    mouse_msg m;            /// 鼠标消息

    while (true)
    {
        m = getmouse(); /// 获取鼠标消息

        /// 检查键盘输入
        if (kbhit())
        {
            int key = ege::getch();
            if (key == '0')
            {
                if (isDrawing && !op.points.empty())
                {
                    globalDrawState.history.push_back(op);
                }
                globalDrawState.currentMode = MODE_NONE; /// 重置模式
                return;
            }
        }

        /// 检查是否在画板区域（右侧）
        if (m.x < MENU_WIDTH)
        {
            /// 如果在菜单区域，跳过处理
            continue;
        }

        /// 左键按下处理
        if (m.is_left() && m.is_down())
        {
            isDrawing = true;
            lastPoint.x = m.x;
            lastPoint.y = m.y;

            /// 添加起点到点集
            op.points.push_back(lastPoint);
        }

        /// 左键释放处理
        if (m.is_left() && m.is_up())
        {
            isDrawing = false;

            /// 如果有点被绘制，添加到历史记录
            if (!op.points.empty())
            {
                globalDrawState.history.push_back(op);

                /// 重置绘图操作
                op = drawOption();
                op.type = MODE_FREE;
                op.color = globalDrawState.currentColor;
            }
        }

        /// 绘制处理
        if (isDrawing && m.is_move())
        {
            /// 绘制线段
            setcolor(op.color);
            line(lastPoint.x, lastPoint.y, m.x, m.y);

            /// 添加当前点到点集
            op.points.push_back(Point(m.x, m.y));

            /// 更新上一个点
            lastPoint.x = m.x;
            lastPoint.y = m.y;
        }
    }
}
/**
 * @brief 此函数用于绘画多边形
 */
void drawPolygon()
{
    delay_ms(100);

    setfillcolor(WHITE);
    bar(100, 50, 700, 150);

    outtextxy(100, 50, "Enter coordinates in format: x1,y1,x2,y2,x3,y3,...");
    outtextxy(100, 70, "Example: 300,200,400,300,350,400,250,400");
    outtextxy(100, 90, "Click OK to confirm");

    char userInput[500] = "";
    int coords[100];
    int pointNum = 0;

    int result = inputbox_getline(
        "Polygon Coordinates",
        "Enter polygon vertices coordinates:\n"
        "Format: x1,y1,x2,y2,x3,y3,...\n"
        "Separate values with commas\n"
        "Example: 300,200,400,300,350,400",
        userInput,
        sizeof(userInput));

    if (result != 1 || strlen(userInput) == 0)
    {
        outtextxy(100, 110, "Input cancelled or empty!");
        delay_ms(1500);
        setfillcolor(WHITE);
        bar(100, 50, 700, 150);
        return;
    }

    /// 解析坐标
    char *token = strtok(userInput, ",");
    while (token != NULL && pointNum < 50)
    {
        /// 去除空格
        while (isspace(*token))
            token++;

        if (*token == '\0')
        {
            token = strtok(NULL, ",");
            continue;
        }

        /// 检查是否为数字
        bool isNumber = true;
        for (int i = 0; token[i] != '\0'; i++)
        {
            if (!isdigit(token[i]) && token[i] != '-')
            {
                isNumber = false;
                break;
            }
        }

        if (!isNumber)
        {
            outtextxy(100, 110, "Error: Invalid number format!");
            delay_ms(2000);
            setfillcolor(WHITE);
            bar(100, 50, 700, 150);
            return;
        }

        coords[pointNum++] = atoi(token);
        token = strtok(NULL, ",");
    }

    /// 验证：至少需要3个点（6个坐标）
    if (pointNum < 6 || pointNum % 2 != 0)
    {
        outtextxy(100, 110, "Error: Need coordinates for at least 3 points!");
        delay_ms(2000);
        setfillcolor(WHITE);
        bar(100, 50, 700, 150);
        return;
    }

    /// 调整坐标到画板区域内
    for (int i = 0; i < pointNum; i += 2)
    {
        if (coords[i] < MENU_WIDTH + 20)
        {
            coords[i] = MENU_WIDTH + 20;
        }
        if (coords[i] > WINDOW_WIDTH - 20)
        {
            coords[i] = WINDOW_WIDTH - 20;
        }
        if (coords[i + 1] < 20)
        {
            coords[i + 1] = 20;
        }
        if (coords[i + 1] > WINDOW_HEIGHT - 20)
        {
            coords[i + 1] = WINDOW_HEIGHT - 20;
        }
    }

    /// 创建绘图操作记录
    drawOption op(MODE_POLYGON, BLACK);
    op.filled = true;
    op.fillColor = LIGHTBLUE;
    op.lineWidth = 2;

    /// 存储所有点
    for (int i = 0; i < pointNum; i += 2)
    {
        op.points.push_back(Point(coords[i], coords[i + 1]));
    }

    /// 绘制多边形
    setcolor(BLACK);
    setfillcolor(LIGHTBLUE);
    setlinewidth(2);
    fillpoly(pointNum / 2, coords);

    /// 添加轮廓
    setcolor(BLACK);
    for (int i = 0; i < pointNum - 2; i += 2)
    {
        line(coords[i], coords[i + 1], coords[i + 2], coords[i + 3]);
    }
    /// 闭合多边形
    line(coords[pointNum - 2], coords[pointNum - 1], coords[0], coords[1]);

    /// 添加到历史记录
    globalDrawState.history.push_back(op);

    outtextxy(100, 110, "Polygon drawn successfully!");
    delay_ms(1500);

    /// 清空提示
    setfillcolor(WHITE);
    bar(100, 50, 700, 150);
}

/**
 * @brief 使用鼠标点击绘制多边形
 * 用户可以点击多个顶点，按右键完成绘制
 */
void drawPolygonWithMouse()
{
    /// 显示提示信息
    setfillcolor(WHITE);
    bar(200, 50, 700, 150);
    outtextxy(200, 50, "Click left mouse button to add polygon vertices");
    outtextxy(200, 70, "Press RIGHT button to finish polygon");
    outtextxy(200, 90, "Press '0' to cancel");

    drawOption op(MODE_POLYGON, globalDrawState.currentColor);
    op.filled = true;
    op.fillColor = LIGHTBLUE;
    op.lineWidth = globalDrawState.lineWidth;

    std::vector<int> coords; /// 用于fillpoly函数的坐标数组
    bool drawing = true;

    while (drawing)
    {
        if (mousemsg())
        {
            mouse_msg m = getmouse();

            /// 检查是否在画板区域
            if (m.x < MENU_WIDTH)
            {
                continue; /// 在菜单区域，忽略
            }

            /// 左键：添加顶点
            if (m.is_left() && m.is_down())
            {
                /// 添加点
                Point vertex(m.x, m.y);
                op.points.push_back(vertex);
                coords.push_back(m.x);
                coords.push_back(m.y);

                /// 显示当前点
                setcolor(RED);
                setfillcolor(YELLOW);
                solidcircle(m.x, m.y, 5);

                /// 显示顶点数量
                char info[100];
                sprintf(info, "Vertices: %d", op.points.size());
                setfillcolor(WHITE);
                bar(100, 110, 300, 130);
                outtextxy(100, 110, info);

                /// 连接点（如果有至少2个点）
                if (op.points.size() >= 2)
                {
                    setcolor(DARKGRAY);
                    int last = op.points.size() - 1;
                    line(op.points[last - 1].x, op.points[last - 1].y,
                         op.points[last].x, op.points[last].y);
                }
            }

            /// 右键：完成绘制
            if (m.is_right() && m.is_down())
            {
                if (op.points.size() >= 3)
                {
                    /// 闭合多边形
                    if (coords.size() >= 6)
                    {
                        setcolor(BLACK);
                        setfillcolor(LIGHTBLUE);
                        setlinewidth(2);
                        fillpoly(coords.size() / 2, &coords[0]);

                        /// 添加轮廓
                        setcolor(BLACK);
                        for (size_t i = 0; i < op.points.size(); i++)
                        {
                            int next = (i + 1) % op.points.size();
                            line(op.points[i].x, op.points[i].y,
                                 op.points[next].x, op.points[next].y);
                        }

                        /// 添加到历史记录
                        globalDrawState.history.push_back(op);

                        outtextxy(100, 130, "Polygon created successfully!");
                        delay_ms(1500);
                    }
                }
                else
                {
                    outtextxy(100, 130, "Need at least 3 vertices!");
                    delay_ms(1500);
                }
                drawing = false;
            }
        }

        /// 键盘检查：按0取消
        if (kbhit())
        {
            int key = ege::getch();
            if (key == '0')
            {
                drawing = false;
                outtextxy(100, 130, "Drawing cancelled!");
                delay_ms(1000);
            }
        }

        delay_ms(50);
    }

    setfillcolor(WHITE);
    bar(200, 50, 700, 150);
}

void drawState::addToHistory(const drawOption &op)
{
    if (history.size() >= 20)
    {
        history.erase(history.begin()); /// 删除最旧的记录
    }
    history.push_back(op); /// 将当前操作加入历史记录
}

void drawState::undo()
{
    /// 检查历史记录是否为空
    if (!history.empty())
    {
        /// 将历史记录中最后一步存储进undoHistory
        undoHistory.push_back(history.back());
        /// 从history中移除最后一次操作，即实现撤销上一步
        history.pop_back();
    }
}

void drawState::redo()
{
    if (!undoHistory.empty())
    {
        history.push_back(undoHistory.back());
        undoHistory.pop_back();
    }
}
bool drawState::redoWithCheck(bool fileReadSuccess)
{
    if (!undoHistory.empty() && fileReadSuccess)
    {
        history.push_back(undoHistory.back());
        undoHistory.pop_back();
        return true;
    }
    return false;
}

void searchGraphics()
{
    if (globalDrawState.history.empty())
    {
        std::cout << "Found nothing\n"
                  << std::endl;
    }
    else
    {
        std::cout << "Found:\n"
                  << std::endl;

        /// 遍历 history 容器
        for (size_t i = 0; i < globalDrawState.history.size(); ++i)
        {
            const drawOption &graphic = globalDrawState.history[i]; // 获取图形对象
            std::cout << "shape " << i + 1 << ": " << graphic.getInfo() << std::endl;
        }
    }
}

void redrawAllGraphics()
{
    /// 重绘白色画布区域
    setfillcolor(WHITE);
    bar(CANVAS_X, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    /// 重绘所有历史图形
    for (const auto &op : globalDrawState.history)
    {
        switch (op.type)
        {
        case MODE_LINE:
            if (op.points.size() >= 2)
            {
                setcolor(BLACK);
                line(op.points[0].x, op.points[0].y, op.points[1].x, op.points[1].y);
            }
            break;
        case MODE_DOT:
            for (const auto &point : op.points)
            {
                setfillcolor(BLACK);
                solidcircle(point.x, point.y, 3);
            }
            break;
        case MODE_CIRCLE:
            setcolor(BLACK);
            circle(op.points[0].x, op.points[0].y, op.radius);
            break;
        case MODE_POLYGON:
            if (op.points.size() >= 3)
            {
                setcolor(BLACK);
                setfillcolor(WHITE);
                /// 多边形重绘
                for (size_t i = 0; i < op.points.size() - 1; ++i)
                {
                    line(op.points[i].x, op.points[i].y, op.points[i + 1].x, op.points[i + 1].y);
                }
                /// 闭合多边形
                line(op.points.back().x, op.points.back().y, op.points[0].x, op.points[0].y);
            }
            break;
        }
    }
}

/**
 * @brief 此函数为用inputbox_getline实现的简易画圆函数
 */
void drawCircleInput()
{
    char input[100];

    /// 让用户输入圆心和半径
    int result = inputbox_getline("Draw Circle",
                                  "Enter center and radius\n"
                                  "Format: centerX,centerY,radius\n"
                                  "Example: 400,300,50",
                                  input,
                                  100);

    if (result != 1)
    {
        return;
    }

    /// 分割字符串
    int centerX, centerY, radius;
    char *token = strtok(input, ",");

    if (token == NULL)
    {
        outtextxy(200, 50, "Wrong format!");
        delay_ms(1000);
        return;
    }
    centerX = atoi(token);

    token = strtok(NULL, ",");
    if (token == NULL)
    {
        outtextxy(200, 50, "Wrong format!");
        delay_ms(1000);
        return;
    }
    centerY = atoi(token);

    token = strtok(NULL, ",");
    if (token == NULL)
    {
        outtextxy(200, 50, "Wrong format!");
        delay_ms(1000);
        return;
    }
    radius = atoi(token);

    /// 检查半径是否为正数
    if (radius <= 0)
    {
        outtextxy(200, 50, "Radius must be positive!");
        delay_ms(1000);
        return;
    }

    /// 画圆
    setcolor(BLACK);
    circle(centerX, centerY, radius);

    /// 保存到历史记录
    drawOption op;
    op.type = MODE_CIRCLE;
    op.color = BLACK;
    op.points.push_back(Point(centerX, centerY));
    op.radius = radius;
    globalDrawState.history.push_back(op);

    outtextxy(20, 350, "Circle drawn!");
    delay_ms(1000);
}

/**
 * @brief 此为用inputbox_getlint实现的简易画点函数
 */

void drawDotInput()
{
    char input[100];

    /// 让用户输入点的坐标
    int result = inputbox_getline("Draw Dot",
                                  "Enter point coordinates\n"
                                  "Format: x,y\n"
                                  "Example: 300,200",
                                  input,
                                  100);

    if (result != 1)
    {
        return;
    }

    /// 分割字符串
    int x, y;
    char *token = strtok(input, ",");

    if (token == NULL)
    {
        outtextxy(200, 50, "Wrong format!");
        delay_ms(1000);
        return;
    }
    x = atoi(token);

    token = strtok(NULL, ",");
    if (token == NULL)
    {
        outtextxy(200, 50, "Wrong format!");
        delay_ms(1000);
        return;
    }
    y = atoi(token);

    /// 画点
    setfillcolor(BLACK);
    solidcircle(x, y, 3);

    /// 保存到历史记录
    drawOption op;
    op.type = MODE_DOT;
    op.color = BLACK;
    op.points.push_back(Point(x, y));
    globalDrawState.history.push_back(op);

    outtextxy(20, 350, "Dot drawn!");
    delay_ms(1000);
}

/**
 * @brief 此为使用inputbox_getline实现的简易画线函数
 */
void drawLineInput()
{
    char input[100];

    /// 让用户输入两个点的坐标
    int result = inputbox_getline("Draw Line",
                                  "Enter start and end points\n"
                                  "Format: startX,startY,endX,endY\n"
                                  "Example: 100,200,300,400",
                                  input,
                                  100);

    if (result != 1)
    {
        return;
    }

    /// 分割字符串
    int x1, y1, x2, y2;
    char *token = strtok(input, ",");

    if (token == NULL)
    {
        outtextxy(200, 50, "Wrong format!");
        delay_ms(1000);
        return;
    }
    x1 = atoi(token);

    token = strtok(NULL, ",");
    if (token == NULL)
    {
        outtextxy(200, 50, "Wrong format!");
        delay_ms(1000);
        return;
    }
    y1 = atoi(token);

    token = strtok(NULL, ",");
    if (token == NULL)
    {
        outtextxy(200, 50, "Wrong format!");
        delay_ms(1000);
        return;
    }
    x2 = atoi(token);

    token = strtok(NULL, ",");
    if (token == NULL)
    {
        outtextxy(200, 50, "Wrong format!");
        delay_ms(1000);
        return;
    }
    y2 = atoi(token);

    /// 画线
    setcolor(BLACK);
    line(x1, y1, x2, y2);

    /// 保存到历史记录
    drawOption op;
    op.type = MODE_LINE;
    op.color = BLACK;
    op.points.push_back(Point(x1, y1));
    op.points.push_back(Point(x2, y2));
    globalDrawState.history.push_back(op);

    outtextxy(20, 350, "Line drawn!");
    delay_ms(1000);
}