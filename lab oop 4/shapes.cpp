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

void CubeShape::Show(HDC hdc)
{
    int left = (std::min)(x1, x2);
    int top = (std::min)(y1, y2);
    int right = (std::max)(x1, x2);
    int bottom = (std::max)(y1, y2);

    int d = (std::min)(right - left,
        bottom - top) / 3;

    HGDIOBJ oldBrush = SelectObject(
        hdc, GetStockObject(NULL_BRUSH));

    RectShape::Show(hdc);

    Rectangle(hdc, left + d, top - d,
        right + d, bottom - d);

    MoveToEx(hdc, left, top, nullptr);
    LineTo(hdc, left + d, top - d);

    MoveToEx(hdc, right, top, nullptr);
    LineTo(hdc, right + d, top - d);

    MoveToEx(hdc, left, bottom, nullptr);
    LineTo(hdc, left + d, bottom - d);

    MoveToEx(hdc, right, bottom, nullptr);
    LineTo(hdc, right + d, bottom - d);

    SelectObject(hdc, oldBrush);
}

void CubeShape::Preview(HDC hdc)
{
    Show(hdc);
}