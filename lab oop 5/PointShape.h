#pragma once
#include "Shape.h"

class PointShape : public Shape
{
public:
    const wchar_t* GetName() const override
    {
        return L"Крапка";
    }

    void Show(HDC hdc) override;
    void Preview(HDC hdc) override;
};
