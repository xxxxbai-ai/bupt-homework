#pragma once
#include <graphics.h>
#include <vector>
#include <sstream>
#include <string>

enum drawMode
{
    MODE_NONE,
    MODE_LINE,
    MODE_DOT,
    MODE_POLYGON,
    MODE_CIRCLE,
    MODE_REDRAW,
    MODE_FREE
};

struct Point
{
    int x;
    int y;
    Point(int _x = 0, int _y = 0) : x(_x), y(_y) {}
};

struct drawOption
{
    drawMode type;
    std::vector<Point> points;
    int radius;
    color_t color;
    /// 填充颜色
    color_t fillColor;
    int lineWidth;
    bool filled;
    /// 默认构造函数
    drawOption() : type(MODE_NONE), radius(0), color(WHITE),
                   fillColor(WHITE), lineWidth(1), filled(false) {}

    /// 带参数的构造函数
    drawOption(drawMode t, color_t c) : type(t), color(c), radius(0),
                                        fillColor(WHITE), lineWidth(1), filled(false) {}

    std::string getTypeName() const
    {
        switch (type)
        {
        case MODE_LINE:
            return "line";
        case MODE_DOT:
            return "dot";
        case MODE_CIRCLE:
            return "circle";
        case MODE_POLYGON:
            return "polygon";
        case MODE_FREE:
            return "freedraw";
        default:
            return "Error";
        }
    }

    std::string getInfo() const
    {
        std::stringstream ss;
        ss << "module: " << getTypeName();
        ss << ", color: " << (int)color;              /// 将颜色转换为整数
        ss << ", numbers of dots: " << points.size(); /// 获取点数

        if (type == MODE_CIRCLE)
        {
            ss << ", r: " << radius; /// 如果是圆形，添加半径
        }

        if (type == MODE_POLYGON)
        {
            ss << ", numbers of sizes: " << points.size(); /// 如果是多边形，添加边数（即点数）
        }

        return ss.str(); /// 返回拼接好的字符串
    }
};

struct drawState
{
    drawMode currentMode;
    color_t currentColor;
    std::vector<drawOption> history;
    std::vector<drawOption> undoHistory; /// 撤销历史记录
    color_t fillColor;
    int lineWidth;
    bool filled;
    drawState() : currentMode(MODE_LINE), currentColor(BLACK),
                  fillColor(WHITE), lineWidth(1), filled(false) {}
    // drawState() : currentMode(MODE_LINE), currentColor(BLACK) {}

    void addToHistory(const drawOption &op);
    /// 添加撤销功能
    void undo();

    /// 添加重做功能
    void redo();
    bool redoWithCheck(bool fileReadSuccess); /// 添加新函数
    /// 查询系统中是否存在某种图形
    std::vector<drawOption> searchByType(drawMode searchType) const
    {
        std::vector<drawOption> results;
        for (const auto &op : history)
        {
            if (op.type == searchType)
            {
                results.push_back(op);
            }
        }
        return results;
    }

    /// 查询包含特定点的图形
    std::vector<drawOption> searchByPoint(int x, int y, int tolerance = 10) const
    {
        std::vector<drawOption> results;
        for (const auto &op : history)
        {
            for (const auto &point : op.points)
            {
                if (abs(point.x - x) <= tolerance && abs(point.y - y) <= tolerance)
                {
                    results.push_back(op);
                    break; /// 找到一点匹配就加入结果
                }
            }
        }
        return results;
    }
};

extern drawState globalDrawState;

void initDrawing();
void setDrawMode(drawMode mode);
void drawLine();
void drawDot();
void freeDrawing();

void drawCircle();
void drawPolygon();
void redo();
void searchGraphics();
void redrawAllGraphics();
void drawPolygonWithMouse();
void drawCircleInput();
void drawLineInput();
void drawDotInput();