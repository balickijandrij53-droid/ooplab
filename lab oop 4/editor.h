#pragma once
#include <windows.h>
#include "shapes.h"

enum ShapeType
{
    POINT_SHAPE,
    LINE_SHAPE,
    RECT_SHAPE,
    ELLIPSE_SHAPE,
    LINE_CIRCLE_SHAPE,
    CUBE_SHAPE
};

class Editor
{
private:
    static const int N = 124;

    Shape** pcshape;
    Shape* current;
    int count;
    int startX, startY;
    bool drawing;
    ShapeType type;

    Shape* CreateShape();

public:
    Editor();
    ~Editor();

    void SetType(ShapeType newType);
    ShapeType GetType() const;

    void OnLButtonDown(HWND hwnd, int x, int y);
    void OnMouseMove(HWND hwnd, int x, int y);
    void OnLButtonUp(HWND hwnd, int x, int y);
    void OnPaint(HDC hdc);
    void OnInitMenuPopup(HMENU menu);
    void Clear();
};