#include "PointShape.h"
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
