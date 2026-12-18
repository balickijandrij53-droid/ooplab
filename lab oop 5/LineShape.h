#pragma once
#include "Shape.h"

class LineShape : virtual public Shape
{
public:
    const wchar_t* GetName() const override
    {
        return L"Лінія";
    }

    void Show(HDC hdc) override;
    void Preview(HDC hdc) override;
};
