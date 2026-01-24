#include <graphics.h>
#include <cmath>
#include <vector>
#include "module1.h"
#include "module2.h"
#include "file.h"

int main()
{
    initgraph(800, 1000);
    setbkcolor(WHITE);
    cleardevice();

    module1(); /// module1 会调用 module2
    closegraph();
    return 0; /// 返回0表示函数正常结束
}