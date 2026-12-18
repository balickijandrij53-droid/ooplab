#include "LineCircleShape.h"
#include <algorithm>
#include <cstdlib>

void LineCircleShape::Show(HDC hdc)
{
    LineShape::Show(hdc);

    const int r = 6;

    HGDIOBJ oldBrush = SelectObject(
        hdc, GetStockObject(WHITE_BRUSH));

    Ellipse(hdc, x1 - r, y1 - r,
        x1 + r, y1 + r);

    Ellipse(hdc, x2 - r, y2 - r,
        x2 + r, y2 + r);

    SelectObject(hdc, oldBrush);
}

void LineCircleShape::Preview(HDC hdc)
{
    Show(hdc);
}
