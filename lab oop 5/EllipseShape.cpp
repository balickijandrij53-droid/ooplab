#include "EllipseShape.h"
#include <algorithm>
#include <cstdlib>

void EllipseShape::Show(HDC hdc)
{
    int rx = std::abs(x2 - x1);
    int ry = std::abs(y2 - y1);

    HBRUSH brush = CreateSolidBrush(RGB(160, 160, 160));
    HGDIOBJ oldBrush = SelectObject(hdc, brush);

    Ellipse(hdc,
        x1 - rx, y1 - ry,
        x1 + rx, y1 + ry);

    SelectObject(hdc, oldBrush);
    DeleteObject(brush);
}

void EllipseShape::Preview(HDC hdc)
{
    int rx = std::abs(x2 - x1);
    int ry = std::abs(y2 - y1);

    HGDIOBJ oldBrush = SelectObject(
        hdc, GetStockObject(NULL_BRUSH));

    Ellipse(hdc,
        x1 - rx, y1 - ry,
        x1 + rx, y1 + ry);

    SelectObject(hdc, oldBrush);
}
