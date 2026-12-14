#include <windows.h>
#include <cwchar>
#include "module1.h"
#include "module2.h"

static wchar_t text[256] = L"";

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg,
    WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case 201:
            if (Func_MOD1(hWnd, text))
                InvalidateRect(hWnd, nullptr, TRUE);
            return 0;

        case 202:
            if (Func_MOD2(hWnd, text))
                InvalidateRect(hWnd, nullptr, TRUE);
            return 0;
        }
        break;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);

        TextOutW(hdc, 30, 30, text, (int)wcslen(text));

        EndPaint(hWnd, &ps);
        return 0;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance,
    HINSTANCE, PWSTR, int nCmdShow)
{
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"Lab1Window";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassW(&wc);

    HMENU menu = CreateMenu();
    AppendMenuW(menu, MF_STRING, 201, L"Робота1");
    AppendMenuW(menu, MF_STRING, 202, L"Робота2");

    HWND hWnd = CreateWindowW(
        L"Lab1Window",
        L"Lab 1 - Variant 23",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        800, 500,
        nullptr, menu, hInstance, nullptr
    );

    if (!hWnd)
        return 1;

    ShowWindow(hWnd, nCmdShow);

    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return 0;
    return 0;
}
