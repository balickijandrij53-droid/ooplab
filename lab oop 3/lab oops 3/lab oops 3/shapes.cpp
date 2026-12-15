#include "shapes.h"
#include <algorithm>
#include <cstdlib>

void PointShape::Show(HDC hdc)
{
    SetPixel(hdc, x1, y1, RGB(0, 0, 0));
}

void PointShape::Preview(HDC hdc)
{
    Show(hdc);
}

void LineShape::Show(HDC hdc)
{
    MoveToEx(hdc, x1, y1, nullptr);
    LineTo(hdc, x2, y2);
}

void LineShape::Preview(HDC hdc)
{
    Show(hdc);
}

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