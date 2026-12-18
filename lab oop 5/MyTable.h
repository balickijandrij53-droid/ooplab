#pragma once
#include <windows.h>
#include <commctrl.h>
#include <string>
#include <vector>

class MyTable
{
private:
    struct Row
    {
        std::wstring name;
        int x1, y1, x2, y2;
    };

    HWND hDialog = nullptr;
    HWND hList = nullptr;

    std::vector<Row> rows;

    static INT_PTR CALLBACK DialogProc(
        HWND hwnd, UINT msg,
        WPARAM wParam, LPARAM lParam);

    void InitColumns();
    void InsertRow(const Row& row);
    void Refresh();

public:
    void Open(HWND parent, HINSTANCE instance);
    void Close();
    void Toggle(HWND parent, HINSTANCE instance);

    void Add(const wchar_t* name,
        int x1, int y1, int x2, int y2);

    void Clear();

    HWND GetHandle() const;
};