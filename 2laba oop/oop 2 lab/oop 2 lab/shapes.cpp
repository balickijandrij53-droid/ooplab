#include "shapes.h"

Shape::Shape(int x1, int y1, int x2, int y2)
    : x1(x1), y1(y1), x2(x2), y2(y2)
{
}

void PointShape::Draw(HDC hdc)
{
    SetPixel(hdc, x1, y1, RGB(0, 0, 0));
}

void LineShape::Draw(HDC hdc)
{
    MoveToEx(hdc, x1, y1, nullptr);
    LineTo(hdc, x2, y2);
}

void RectangleShape::Draw(HDC hdc)
{
    HGDIOBJ oldBrush = SelectObject(
        hdc, GetStockObject(NULL_BRUSH));

    Rectangle(hdc, x1, y1, x2, y2);

    SelectObject(hdc, oldBrush);
}

void EllipseShape::Draw(HDC hdc)
{
    HBRUSH brush = CreateSolidBrush(RGB(255, 165, 0));
    HGDIOBJ oldBrush = SelectObject(hdc, brush);

    Ellipse(hdc, x1, y1, x2, y2);

    SelectObject(hdc, oldBrush);
    DeleteObject(brush);
}