#pragma once
#include <windows.h>

class Shape
{
protected:
    int x1, y1, x2, y2;

public:
    Shape(int x1, int y1, int x2, int y2);
    virtual void Draw(HDC hdc) = 0;
    virtual ~Shape() = default;
};

class PointShape : public Shape
{
public:
    using Shape::Shape;
    void Draw(HDC hdc) override;
};

class LineShape : public Shape
{
public:
    using Shape::Shape;
    void Draw(HDC hdc) override;
};

class RectangleShape : public Shape
{
public:
    using Shape::Shape;
    void Draw(HDC hdc) override;
};

class EllipseShape : public Shape
{
public:
    using Shape::Shape;
    void Draw(HDC hdc) override;
};
