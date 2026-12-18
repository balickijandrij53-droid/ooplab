#pragma once
#include "LineShape.h"
#include "EllipseShape.h"

class LineCircleShape : public LineShape,
    public EllipseShape
{
public:
    const wchar_t* GetName() const override
    {
        return L"Лінія з кружечками";
    }

    void Show(HDC hdc) override;
    void Preview(HDC hdc) override;
};
