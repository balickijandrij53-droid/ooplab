#pragma once
#include "LineShape.h"
#include "RectShape.h"

class CubeShape : public LineShape,
    public RectShape
{
public:
    const wchar_t* GetName() const override
    {
        return L"Каркас куба";
    }

    void Show(HDC hdc) override;
    void Preview(HDC hdc) override;
};
