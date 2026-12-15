#pragma once
#include <windows.h>

class Shape
{
protected:
    int x1, y1, x2, y2;

public:
    virtual ~Shape() = default;

    void Set(int ax, int ay, int bx, int by)
    {
        x1 = ax;
        y1 = ay;
        x2 = bx;
        y2 = by;
    }

    virtual void Show(HDC hdc) = 0;
    virtual void Preview(HDC hdc) = 0;
};

class PointShape : public Shape
{
public:
    void Show(HDC hdc) override;
    void Preview(HDC hdc) override;
};

class LineShape : public Shape
{
public:
    void Show(HDC hdc) override;
    void Preview(HDC hdc) override;
};

class RectShape : public Shape
{
public:
    void Show(HDC hdc) override;
    void Preview(HDC hdc) override;
};

class EllipseShape : public Shape
{
public:
    void Show(HDC hdc) override;
    void Preview(HDC hdc) override;
};
