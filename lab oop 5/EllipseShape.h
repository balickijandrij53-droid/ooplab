#pragma once
#include "Shape.h"

class EllipseShape : virtual public Shape
{
public:
    const wchar_t* GetName() const override
    {
        return L"Еліпс";
    }

    void Show(HDC hdc) override;
    void Preview(HDC hdc) override;
};
