#include <windows.h>
#include <windowsx.h>
#include <cstdlib>
#include "shapes.h"

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

static const int N = 123;
static Shape* objects[N] = {};
static int count = 0;
static int selected = 1;

static int x, y, currentX, currentY;
static bool drawing = false;
static HMENU shapesMenu;

void ClearObjects()
{
    for (int i = 0; i < count; i++)
    {
        delete objects[i];
        objects[i] = nullptr;
    }

    count = 0;
}

void DrawPreview(HDC hdc)
{
    HPEN pen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    HGDIOBJ oldBrush = SelectObject(
        hdc, GetStockObject(NULL_BRUSH));

    int oldMode = SetBkMode(hdc, TRANSPARENT);

    int dx = abs(currentX - x);
    int dy = abs(currentY - y);

    switch (selected)
    {
    case 1:
        SetPixel(hdc, currentX, currentY, RGB(0, 0, 0));
        break;

    case 2:
        MoveToEx(hdc, x, y, nullptr);
        LineTo(hdc, currentX, currentY);
        break;

    case 3:
        Rectangle(hdc, x - dx, y - dy,
            x + dx, y + dy);
        break;

    case 4:
        Ellipse(hdc,
            min(x, currentX),
            min(y, currentY),
            max(x, currentX),
            max(y, currentY));
        break;
    }

    SetBkMode(hdc, oldMode);
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg,
    WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_COMMAND:
    {
        int id = LOWORD(wParam);

        if (id >= 1 && id <= 4)
        {
            selected = id;

            CheckMenuRadioItem(shapesMenu,
                1, 4, selected, MF_BYCOMMAND);
        }

        if (id == 5)
        {
            ClearObjects();
            InvalidateRect(hwnd, nullptr, TRUE);
        }

        if (id == 6)
            DestroyWindow(hwnd);

        if (id == 7)
        {
            MessageBoxW(hwnd,
                L"Графічний редактор\n"
                L"Лабораторна робота №2\n"
                L"Варіант 23\n"
                L"Олійник Андрій, ІМ-51",
                L"Про програму", MB_OK);
        }

        return 0;
    }

    case WM_LBUTTONDOWN:
        if (count >= N)
            return 0;

        x = GET_X_LPARAM(lParam);
        y = GET_Y_LPARAM(lParam);

        currentX = x;
        currentY = y;

        drawing = true;
        SetCapture(hwnd);
        return 0;

    case WM_MOUSEMOVE:
        if (drawing)
        {
            currentX = GET_X_LPARAM(lParam);
            currentY = GET_Y_LPARAM(lParam);

            InvalidateRect(hwnd, nullptr, TRUE);
        }
        return 0;

    case WM_LBUTTONUP:
    {
        if (!drawing)
            return 0;

        drawing = false;
        ReleaseCapture();

        int x2 = GET_X_LPARAM(lParam);
        int y2 = GET_Y_LPARAM(lParam);

        int dx = abs(x2 - x);
        int dy = abs(y2 - y);

        switch (selected)
        {
        case 1:
            objects[count++] =
                new PointShape(x, y, x, y);
            break;

        case 2:
            objects[count++] =
                new LineShape(x, y, x2, y2);
            break;

        case 3:
            objects[count++] = new RectangleShape(
                x - dx, y - dy,
                x + dx, y + dy);
            break;

        case 4:
            objects[count++] = new EllipseShape(
                min(x, x2), min(y, y2),
                max(x, x2), max(y, y2));
            break;
        }

        InvalidateRect(hwnd, nullptr, TRUE);
        return 0;
    }

    case WM_CAPTURECHANGED:
        drawing = false;
        InvalidateRect(hwnd, nullptr, TRUE);
        return 0;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        for (int i = 0; i < count; i++)
            objects[i]->Draw(hdc);

        if (drawing)
            DrawPreview(hdc);

        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_DESTROY:
        ClearObjects();
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance,
    HINSTANCE, PWSTR, int nCmdShow)
{
    WNDCLASSW wc = {};

    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"GraphicEditor";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassW(&wc);

    HMENU menu = CreateMenu();
    HMENU fileMenu = CreatePopupMenu();
    shapesMenu = CreatePopupMenu();
    HMENU helpMenu = CreatePopupMenu();

    AppendMenuW(fileMenu, MF_STRING, 5, L"Очистити все");
    AppendMenuW(fileMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(fileMenu, MF_STRING, 6, L"Вихід");

    AppendMenuW(shapesMenu, MF_STRING, 1, L"Крапка");
    AppendMenuW(shapesMenu, MF_STRING, 2, L"Лінія");
    AppendMenuW(shapesMenu, MF_STRING, 3, L"Прямокутник");
    AppendMenuW(shapesMenu, MF_STRING, 4, L"Еліпс");

    AppendMenuW(helpMenu, MF_STRING, 7, L"Про програму");

    AppendMenuW(menu, MF_POPUP,
        (UINT_PTR)fileMenu, L"Файл");

    AppendMenuW(menu, MF_POPUP,
        (UINT_PTR)shapesMenu, L"Об'єкти");

    AppendMenuW(menu, MF_POPUP,
        (UINT_PTR)helpMenu, L"Довідка");

    CheckMenuRadioItem(shapesMenu,
        1, 4, selected, MF_BYCOMMAND);

    HWND hwnd = CreateWindowExW(
        0, L"GraphicEditor",
        L"Лабораторна робота 2. Варіант 23",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        900, 600, nullptr, menu,
        hInstance, nullptr);

    if (!hwnd)
        return 0;

    ShowWindow(hwnd, nCmdShow);

    MSG msg = {};

    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return 0;
}