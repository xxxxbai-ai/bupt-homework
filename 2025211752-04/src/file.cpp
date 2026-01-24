#include "file.h"
#include "menu.h"
#include <string.h>

/**
 * @brief 将当前画板中的所有图形保存到文件
 * @param filename 文件名
 * @param state 绘图状态（包含所有图形历史）
 * @return 成功返回true，失败返回false
 */

// bool saveToFile(const char *filename, const drawState *state)
// {
//     FILE *file = fopen(filename, "w");
//     if (file == NULL)
//     {
//         outtextxy(200, 100, "Failed to create file!");
//         delay_ms(1000);
//         return false;
//     }
//     // 写入图形数量
//     fprintf(file, "%zu\n", state->history.size());

//     // 遍历所有图形写入每个图形的信息
//     const drawOption *ptr = state->history.data();
//     for (size_t i = 0; i < state->history.size(); i++, ptr++)
//     {
//         // 写入图形类型，颜色
//         fprintf(file, "%d %d", (int)ptr->type, (int)ptr->color);
//         // 写入图形点数
//         fprintf(file, "%zu", ptr->points.size());
//         // 写点的坐标
//         const Point *pointPtr = ptr->points.data();
//         for (size_t j = 0; j < ptr->points.size(); j++)
//         {
//             fprintf(file, "%d %d", pointPtr->x, pointPtr->y);
//         }
//         if (ptr->type == MODE_CIRCLE)
//         {
//             fprintf(file, "%d", ptr->radius);
//         }

//         fprintf(file, "\n");
//     }
//     fclose(file);

//     char msg[100];
//     sprintf(msg, "Saved %zu shapes to %s", state->history.size(), filename);
//     outtextxy(200, 100, msg);
//     delay(500);
//     return true;
// }
bool saveToFile(const char *filename, const drawState *state)
{
    // 显示正在尝试保存
    setfillcolor(WHITE);
    bar(200, 50, 600, 200);
    outtextxy(200, 50, "Attempting to save...");

    char debugMsg[200];
    sprintf(debugMsg, "Filename: %s", filename);
    outtextxy(200, 70, debugMsg);

    delay_ms(500);

    // 尝试打开文件
    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        // 获取错误信息
        char errorMsg[100];
        sprintf(errorMsg, "Error creating file!");
        outtextxy(200, 90, errorMsg);

        // 显示错误码
        sprintf(errorMsg, "errno: %d", errno);
        outtextxy(200, 110, errorMsg);

        // 常见的errno含义
        if (errno == EACCES)
        {
            outtextxy(200, 130, "Permission denied!");
        }
        else if (errno == ENOENT)
        {
            outtextxy(200, 130, "Path not found!");
        }
        else if (errno == EINVAL)
        {
            outtextxy(200, 130, "Invalid filename!");
        }

        delay_ms(3000);
        return false;
    }

    // 文件打开成功
    outtextxy(200, 90, "File opened successfully!");
    delay_ms(500);

    // 写入图形数量
    size_t shapeCount = state->history.size();
    fprintf(file, "%zu\n", shapeCount);
    outtextxy(200, 110, "Writing shapes...");

    // 遍历写入图形
    const drawOption *ptr = state->history.data();
    for (size_t i = 0; i < shapeCount; i++, ptr++)
    {
        fprintf(file, "%d %d ", (int)ptr->type, (int)ptr->color);
        fprintf(file, "%zu ", ptr->points.size());

        const Point *pointPtr = ptr->points.data();
        for (size_t j = 0; j < ptr->points.size(); j++, pointPtr++)
        {
            fprintf(file, "%d %d ", pointPtr->x, pointPtr->y);
        }

        if (ptr->type == MODE_CIRCLE)
        {
            fprintf(file, "%d ", ptr->radius);
        }
        fprintf(file, "\n");
    }

    // 确保写入完成
    fflush(file);
    fclose(file);

    // 显示成功信息
    setfillcolor(WHITE);
    bar(200, 50, 600, 200);

    outtextxy(200, 50, "Saved successfully!");
    sprintf(debugMsg, "File: %s", filename);
    outtextxy(200, 70, debugMsg);
    sprintf(debugMsg, "Shapes saved: %zu", shapeCount);
    outtextxy(200, 90, debugMsg);

    // 显示完整路径（如果可能）
    char fullPath[300];
#ifdef _WIN32
    _fullpath(fullPath, filename, sizeof(fullPath));
#else
    realpath(filename, fullPath);
#endif
    sprintf(debugMsg, "Full path: %s", fullPath);
    outtextxy(200, 110, debugMsg);

    delay_ms(4000);
    return true;
}

/**
 * @brief 从文件中读取图形数据并重绘画板
 * @param filename 文件名
 * @param state 绘图状态指针（将文件数据读入）
 * @return 成功返回true，失败返回false
 */
// bool loadFromFile(const char *filename, drawState *state)
// {
//     FILE *file = fopen(filename, "r");
//     if (file == NULL)
//     {
//         outtextxy(200, 100, "Failed to open file!");
//         delay(200);
//         return false;
//     }
//     state->history.clear();
//     state->undoHistory.clear();

//     size_t shapeCount;
//     fscanf(file, "%zu\n", &shapeCount);

//     for (size_t i = 0; i < shapeCount; i++)
//     {
//         drawOption op;
//         int type;
//         int color;
//         size_t pointCount;

//         fscanf(file, "%d %d ", &type, &color);
//         op.type = (drawMode)type;
//         op.color = (color_t)color;

//         fscanf(file, "%zu", &pointCount);

//         for (size_t j = 0; j < pointCount; j++)
//         {
//             int x;
//             int y;
//             fscanf(file, "%d %d", &x, &y);
//             op.points.push_back(Point(x, y));
//         }
//         if (op.type == MODE_CIRCLE)
//         {
//             fscanf(file, "%d", &op.radius);
//         }
//         state->history.push_back(op);

//         fscanf(file, "\n");
//     }
//     fclose(file);
//     redrawAllGraphics();

//     return true;
// }
bool loadFromFile(const char *filename, drawState *state)
{
    // 显示加载状态
    setfillcolor(WHITE);
    bar(200, 50, 600, 200);
    outtextxy(200, 50, "Loading file...");

    char debugMsg[200];
    sprintf(debugMsg, "File: %s", filename);
    outtextxy(200, 70, debugMsg);
    delay_ms(1000);

    // 打开文件
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        outtextxy(200, 90, "ERROR: File not found!");
        delay_ms(2000);
        return false;
    }

    setfillcolor(WHITE);
    bar(CANVAS_X, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
    state->history.clear();
    state->undoHistory.clear();

    // 读取图形数量
    size_t shapeCount;
    if (fscanf(file, "%zu", &shapeCount) != 1)
    {
        outtextxy(200, 90, "ERROR: Invalid file format!");
        fclose(file);
        delay_ms(2000);
        return false;
    }

    // 跳过换行符
    fgetc(file);

    sprintf(debugMsg, "Found %zu shapes", shapeCount);
    outtextxy(200, 90, debugMsg);
    delay_ms(500);

    // 逐个读取图形
    int loadedCount = 0;
    for (size_t i = 0; i < shapeCount; i++)
    {
        drawOption op;
        int type, color;
        size_t pointCount;

        // 调试：显示正在读取第几个图形
        sprintf(debugMsg, "Loading shape %zu...", i + 1);
        outtextxy(200, 110, debugMsg);

        // 读取类型和颜色
        if (fscanf(file, "%d %d", &type, &color) != 2)
        {
            sprintf(debugMsg, "Error at shape %zu: type/color", i + 1);
            outtextxy(200, 130, debugMsg);
            break;
        }

        op.type = (drawMode)type;
        op.color = (color_t)color;

        // 读取点数
        if (fscanf(file, "%zu", &pointCount) != 1)
        {
            sprintf(debugMsg, "Error at shape %zu: point count", i + 1);
            outtextxy(200, 130, debugMsg);
            break;
        }

        // 读取所有点
        for (size_t j = 0; j < pointCount; j++)
        {
            int x, y;
            if (fscanf(file, "%d %d", &x, &y) != 2)
            {
                sprintf(debugMsg, "Error at shape %zu point %zu", i + 1, j + 1);
                outtextxy(200, 130, debugMsg);
                fclose(file);
                delay_ms(2000);
                return false;
            }
            op.points.push_back(Point(x, y));
        }

        // 如果是圆形，读取半径
        if (op.type == MODE_CIRCLE)
        {
            if (fscanf(file, "%d", &op.radius) != 1)
            {
                sprintf(debugMsg, "Error at shape %zu: radius", i + 1);
                outtextxy(200, 130, debugMsg);
                fclose(file);
                delay_ms(2000);
                return false;
            }
        }

        // 添加到历史记录
        state->history.push_back(op);
        loadedCount++;

        // 显示进度
        sprintf(debugMsg, "Loaded: %d/%zu", loadedCount, shapeCount);
        outtextxy(200, 150, debugMsg);

        // 跳过行末的空格或换行
        int ch;
        while ((ch = fgetc(file)) == ' ')
        {
        } // 跳过空格
        if (ch != '\n' && ch != EOF)
        {
            ungetc(ch, file); // 如果不是换行符，放回去
        }
    }

    fclose(file);

    // 显示最终结果
    setfillcolor(WHITE);
    bar(200, 50, 600, 200);

    if (loadedCount == shapeCount)
    {
        outtextxy(200, 50, "Load successful!");
        sprintf(debugMsg, "Loaded %d shapes", loadedCount);
        outtextxy(200, 70, debugMsg);

        // 立即重绘画板
        redrawAllGraphics();

        delay_ms(2000);
        return true;
    }
    else
    {
        sprintf(debugMsg, "Partial load: %d/%zu", loadedCount, shapeCount);
        outtextxy(200, 50, "Load incomplete!");
        outtextxy(200, 70, debugMsg);
        delay_ms(3000);
        return false;
    }
}
/**
 * @brief 使用指针遍历图形数组并显示信息
 * @param state 绘图状态指针
 */
void traverseGraphicsWithPointer(const drawState *state)
{
    // 清空显示区域
    setfillcolor(LIGHTBLUE);
    bar(20, 300, MENU_WIDTH - 20, 450);

    outtextxy(20, 300, "Graphics Info:");

    // 使用指针遍历
    const drawOption *ptr = state->history.data();
    int yPos = 320;

    for (size_t i = 0; i < state->history.size(); i++, ptr++)
    {
        char info[100];

        // 使用指针访问成员
        sprintf(info, "Shape %zu: %s, Points: %zu",
                i + 1, ptr->getTypeName().c_str(), ptr->points.size());

        // 显示在菜单区域
        if (yPos < 450)
        {
            outtextxy(20, yPos, info);
            yPos += 20;
        }
    }

    if (state->history.empty())
    {
        outtextxy(20, 320, "No graphics found.");
    }
}
