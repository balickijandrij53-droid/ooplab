#pragma once
#include <windows.h>
#include <commctrl.h>

#pragma comment(lib, "comctl32.lib")

#define ID_POINT       101
#define ID_LINE        102
#define ID_RECT        103
#define ID_ELLIPSE     104
#define ID_LINE_CIRCLE 105
#define ID_CUBE        106

class Toolbar
{
private:
    HWND hToolbar;

public:
    Toolbar();

    void Create(HWND hwnd, HINSTANCE hInstance);
    void Resize();
    void SetActive(int id);
    void OnNotify(LPARAM lParam);

    HWND GetHandle() const;
};