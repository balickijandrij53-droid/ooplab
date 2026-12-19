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
void LineCircleShape::Show(HDC hdc)
{
    const int ax = x1, ay = y1, bx = x2, by = y2;
    const int r = 6;

    LineShape::Show(hdc);

    Set(ax, ay, ax + r, ay + r);
    EllipseShape::Show(hdc);

    Set(bx, by, bx + r, by + r);
    EllipseShape::Show(hdc);

    Set(ax, ay, bx, by);
}

void LineCircleShape::Preview(HDC hdc)
{
    Show(hdc);
}

void CubeShape::Show(HDC hdc)
{
    const int ax = x1, ay = y1, bx = x2, by = y2;
    const int left = (std::min)(ax, bx);
    const int top = (std::min)(ay, by);
    const int right = (std::max)(ax, bx);
    const int bottom = (std::max)(ay, by);
    const int d = (std::min)(right - left, bottom - top) / 3;

    RectShape::Show(hdc);

    Set(left + d, top - d, right + d, bottom - d);
    RectShape::Show(hdc);

    Set(left, top, left + d, top - d);
    LineShape::Show(hdc);

    Set(right, top, right + d, top - d);
    LineShape::Show(hdc);

    Set(left, bottom, left + d, bottom - d);
    LineShape::Show(hdc);

    Set(right, bottom, right + d, bottom - d);
    LineShape::Show(hdc);

    Set(ax, ay, bx, by);
}

void CubeShape::Preview(HDC hdc)
{
    Show(hdc);
}
