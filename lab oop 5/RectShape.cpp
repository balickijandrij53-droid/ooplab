#include "RectShape.h"
#include <algorithm>
#include <cstdlib>

void RectShape::Show(HDC hdc)
{
    HGDIOBJ oldBrush = SelectObject(
        hdc, GetStockObject(NULL_BRUSH));

    Rectangle(hdc,
        (std::min)(x1, x2),
        (std::min)(y1, y2),
        (std::max)(x1, x2),
        (std::max)(y1, y2));

    SelectObject(hdc, oldBrush);
}

void RectShape::Preview(HDC hdc)
{
    Show(hdc);
}
