#pragma once
#include <windows.h>

class Shape
{
protected:
    int x1 = 0, y1 = 0, x2 = 0, y2 = 0;

public:
    virtual ~Shape() = default;

    void Set(int ax, int ay, int bx, int by)
    {
        x1 = ax;
        y1 = ay;
        x2 = bx;
        y2 = by;
    }

    int GetX1() const { return x1; }
    int GetY1() const { return y1; }
    int GetX2() const { return x2; }
    int GetY2() const { return y2; }

    virtual const wchar_t* GetName() const = 0;

    virtual void Show(HDC hdc) = 0;
    virtual void Preview(HDC hdc) = 0;
};
