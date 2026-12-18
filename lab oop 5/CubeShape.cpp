#include "CubeShape.h"
#include <algorithm>
#include <cstdlib>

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
