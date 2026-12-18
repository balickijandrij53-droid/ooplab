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

class MyEditor
{
private:
    static const int N = 124;

    Shape** pcshape;
    Shape* current;
    int count;
    int startX, startY;
    bool drawing;
    ShapeType type;

    MyEditor();
    ~MyEditor();

    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;

    Shape* CreateShape();

public:
    static MyEditor& GetInstance()
    {
        static MyEditor instance;
        return instance;
    }

    void SetType(ShapeType newType);
    ShapeType GetType() const;

    void OnLButtonDown(HWND hwnd, int x, int y);
    void OnMouseMove(HWND hwnd, int x, int y);
    void OnLButtonUp(HWND hwnd, int x, int y);
    void OnPaint(HDC hdc);
    void OnInitMenuPopup(HMENU menu);
    void Clear();

    int GetCount() const;
    const Shape* GetShape(int index) const;
};