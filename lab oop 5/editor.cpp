#include "editor.h"

MyEditor::MyEditor()
{
    pcshape = new Shape * [N];
    current = nullptr;
    count = 0;
    drawing = false;
    type = POINT_SHAPE;
    startX = startY = 0;
}

MyEditor::~MyEditor()
{
    Clear();
    delete[] pcshape;
}

Shape* MyEditor::CreateShape()
{
    switch (type)
    {
    case POINT_SHAPE:
        return new PointShape();

    case LINE_SHAPE:
        return new LineShape();

    case RECT_SHAPE:
        return new RectShape();

    case ELLIPSE_SHAPE:
        return new EllipseShape();

    case LINE_CIRCLE_SHAPE:
        return new LineCircleShape();

    case CUBE_SHAPE:
        return new CubeShape();
    }

    return nullptr;
}

void MyEditor::SetType(ShapeType newType)
{
    type = newType;
}

ShapeType MyEditor::GetType() const
{
    return type;
}

void MyEditor::OnLButtonDown(HWND hwnd, int x, int y)
{
    if (count >= N || drawing)
        return;

    startX = x;
    startY = y;

    current = CreateShape();

    if (!current)
        return;

    current->Set(x, y, x, y);
    drawing = true;

    SetCapture(hwnd);
    InvalidateRect(hwnd, nullptr, TRUE);
}

void MyEditor::OnMouseMove(HWND hwnd, int x, int y)
{
    if (!drawing || !current)
        return;

    current->Set(startX, startY, x, y);
    InvalidateRect(hwnd, nullptr, TRUE);
}

void MyEditor::OnLButtonUp(HWND hwnd, int x, int y)
{
    if (!drawing || !current)
        return;

    current->Set(startX, startY, x, y);

    pcshape[count++] = current;
    current = nullptr;
    drawing = false;

    ReleaseCapture();
    InvalidateRect(hwnd, nullptr, TRUE);
}

void MyEditor::OnPaint(HDC hdc)
{
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HGDIOBJ oldPen = SelectObject(hdc, pen);

    for (int i = 0; i < count; i++)
        pcshape[i]->Show(hdc);

    if (drawing && current)
        current->Preview(hdc);

    SelectObject(hdc, oldPen);
    DeleteObject(pen);
}

void MyEditor::OnInitMenuPopup(HMENU menu)
{
    CheckMenuRadioItem(
        menu,
        101,
        106,
        101 + static_cast<int>(type),
        MF_BYCOMMAND);
}

void MyEditor::Clear()
{
    for (int i = 0; i < count; i++)
        delete pcshape[i];

    count = 0;

    delete current;
    current = nullptr;
    drawing = false;
}

int MyEditor::GetCount() const
{
    return count;
}

const Shape* MyEditor::GetShape(int index) const
{
    if (index < 0 || index >= count)
        return nullptr;

    return pcshape[index];
}