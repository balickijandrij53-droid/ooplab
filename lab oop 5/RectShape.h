#pragma once
#include "Shape.h"

class RectShape : virtual public Shape
{
public:
    const wchar_t* GetName() const override
    {
        return L"Прямокутник";
    }

    void Show(HDC hdc) override;
    void Preview(HDC hdc) override;
};
