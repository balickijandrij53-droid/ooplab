
#include <windows.h>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")

constexpr UINT DRAW = WM_APP + 2;

std::vector<POINT> points;

bool ReadClipboard(HWND hwnd)
{
    if (!OpenClipboard(hwnd))
        return false;

    HANDLE data = GetClipboardData(CF_UNICODETEXT);

    if (!data)
    {
        CloseClipboard();
        return false;
    }

    const wchar_t* text =
        static_cast<const wchar_t*>(GlobalLock(data));

    if (!text)
    {
        CloseClipboard();
        return false;
    }

    std::wstring content(text);

    GlobalUnlock(data);
    CloseClipboard();

    std::wistringstream stream(content);
    std::wstring header;

    std::getline(stream, header);

    points.clear();

    POINT p;

    while (stream >> p.x >> p.y)
        points.push_back(p);

    return !points.empty();
}

void DrawGraph(HWND hwnd, HDC dc)
{
    RECT rect;
    GetClientRect(hwnd, &rect);

    int left = 55;
    int top = 30;
    int right = rect.right - 30;
    int bottom = rect.bottom - 50;

    if (right <= left || bottom <= top)
        return;

    MoveToEx(dc, left, top, nullptr);
    LineTo(dc, left, bottom);
    LineTo(dc, right, bottom);

    TextOutW(dc, right, bottom + 10, L"X", 1);
    TextOutW(dc, left - 20, top, L"Y", 1);

    if (points.empty())
        return;

    long minX = points[0].x;
    long maxX = points[0].x;
    long minY = points[0].y;
    long maxY = points[0].y;

    for (const auto& p : points)
    {
        minX = (std::min)(minX, p.x);
        maxX = (std::max)(maxX, p.x);
        minY = (std::min)(minY, p.y);
        maxY = (std::max)(maxY, p.y);
    }

    double rangeX = double(maxX) - minX;
    double rangeY = double(maxY) - minY;

    if (rangeX == 0) rangeX = 1;
    if (rangeY == 0) rangeY = 1;

    HPEN pen = CreatePen(PS_SOLID, 2, RGB(0, 80, 200));
    HBRUSH brush = CreateSolidBrush(RGB(0, 80, 200));

    HGDIOBJ oldPen = SelectObject(dc, pen);
    HGDIOBJ oldBrush = SelectObject(dc, brush);

    for (size_t i = 0; i < points.size(); i++)
    {
        int x = left + int(
            (double(points[i].x) - minX) /
            rangeX * (right - left));

        int y = bottom - int(
            (double(points[i].y) - minY) /
            rangeY * (bottom - top));

        if (i == 0)
            MoveToEx(dc, x, y, nullptr);
        else
            LineTo(dc, x, y);

        Ellipse(dc, x - 3, y - 3, x + 3, y + 3);
    }

    SelectObject(dc, oldPen);
    SelectObject(dc, oldBrush);

    DeleteObject(pen);
    DeleteObject(brush);

    std::wstring label =
        L"\u041A\u0456\u043B\u044C\u043A\u0456\u0441\u0442\u044C "
        L"\u0442\u043E\u0447\u043E\u043A: " +
        std::to_wstring(points.size());

    TextOutW(dc, 70, 5, label.c_str(),
        static_cast<int>(label.size()));
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg,
    WPARAM wp, LPARAM lp)
{
    switch (msg)
    {
    case DRAW:
        if (ReadClipboard(hwnd))
        {
            ShowWindow(hwnd, SW_SHOWNORMAL);
            InvalidateRect(hwnd, nullptr, TRUE);
        }
        else
        {
            MessageBoxW(hwnd,
                L"\u041D\u0435 "
                L"\u0432\u0434\u0430\u043B\u043E\u0441\u044F "
                L"\u043E\u0442\u0440\u0438\u043C\u0430\u0442\u0438 "
                L"\u043A\u043E\u043E\u0440\u0434\u0438\u043D\u0430\u0442\u0438.",
                L"Object3", MB_OK);
        }

        return 0;

    case WM_SIZE:
        InvalidateRect(hwnd, nullptr, TRUE);
        return 0;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);

        DrawGraph(hwnd, dc);

        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI wWinMain(HINSTANCE instance,
    HINSTANCE, PWSTR, int show)
{
    WNDCLASSW wc = {};

    wc.hInstance = instance;
    wc.lpfnWndProc = WndProc;
    wc.lpszClassName = L"Lab6Object3";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowW(
        L"Lab6Object3",
        L"Object3 - \u0413\u0440\u0430\u0444\u0456\u043A",
        WS_OVERLAPPEDWINDOW,
        450, 100, 750, 550,
        nullptr, nullptr, instance, nullptr);

    if (!hwnd) return 0;

    ShowWindow(hwnd, show);

    MSG msg;

    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return 0;
}
