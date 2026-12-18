#include "LineShape.h"
#include <algorithm>
#include <cstdlib>

void LineShape::Show(HDC hdc)
{
    MoveToEx(hdc, x1, y1, nullptr);
    LineTo(hdc, x2, y2);
}

void LineShape::Preview(HDC hdc)
{
    Show(hdc);
}
