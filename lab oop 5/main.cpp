#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <fstream>
#include "editor.h"
#include "toolbar.h"
#include "MyTable.h"

#define ID_CLEAR 201
#define ID_EXIT 202
#define ID_ABOUT 301
#define ID_TABLE 401

class Application
{
private:
    MyEditor& editor = MyEditor::GetInstance();
    Toolbar toolbar;
    MyTable table;

    void SaveShape(const Shape* shape)
    {
        if (!shape)
            return;

        std::ofstream file("shapes.txt", std::ios::app);

        if (!file)
        {
            MessageBoxW(nullptr,
                L"Не вдалося відкрити shapes.txt",
                L"Помилка", MB_OK | MB_ICONERROR);
            return;
        }

        const wchar_t* name = shape->GetName();

        int size = WideCharToMultiByte(
            CP_UTF8, 0, name, -1,
            nullptr, 0, nullptr, nullptr);

        if (size <= 0)
            return;

        std::string text(size, '\0');

        WideCharToMultiByte(
            CP_UTF8, 0, name, -1,
            &text[0], size, nullptr, nullptr);

        text.pop_back();

        file << text << '\t'
            << shape->GetX1() << '\t'
            << shape->GetY1() << '\t'
            << shape->GetX2() << '\t'
            << shape->GetY2() << '\n';
    }

public:
    HWND GetTableHandle() const
    {
        return table.GetHandle();
    }

    LRESULT HandleMessage(HWND hwnd, UINT msg,
        WPARAM wParam, LPARAM lParam)
    {
        switch (msg)
        {
        case WM_CREATE:
        {
            HMENU menu = CreateMenu();
            HMENU file = CreatePopupMenu();
            HMENU objects = CreatePopupMenu();
            HMENU view = CreatePopupMenu();
            HMENU help = CreatePopupMenu();

            AppendMenuW(file, MF_STRING,
                ID_CLEAR, L"Очистити");
            AppendMenuW(file, MF_STRING,
                ID_EXIT, L"Вихід");

            AppendMenuW(objects, MF_STRING,
                ID_POINT, L"Крапка");
            AppendMenuW(objects, MF_STRING,
                ID_LINE, L"Лінія");
            AppendMenuW(objects, MF_STRING,
                ID_RECT, L"Прямокутник");
            AppendMenuW(objects, MF_STRING,
                ID_ELLIPSE, L"Еліпс");
            AppendMenuW(objects, MF_STRING,
                ID_LINE_CIRCLE, L"Лінія з кружечками");
            AppendMenuW(objects, MF_STRING,
                ID_CUBE, L"Каркас куба");

            AppendMenuW(view, MF_STRING,
                ID_TABLE, L"Таблиця об'єктів");

            AppendMenuW(help, MF_STRING,
                ID_ABOUT, L"Про програму");

            AppendMenuW(menu, MF_POPUP,
                (UINT_PTR)file, L"Файл");
            AppendMenuW(menu, MF_POPUP,
                (UINT_PTR)objects, L"Об'єкти");
            AppendMenuW(menu, MF_POPUP,
                (UINT_PTR)view, L"Вигляд");
            AppendMenuW(menu, MF_POPUP,
                (UINT_PTR)help, L"Довідка");

            SetMenu(hwnd, menu);

            toolbar.Create(hwnd,
                GetModuleHandleW(nullptr));

            return 0;
        }

        case WM_SIZE:
            toolbar.Resize();
            return 0;

        case WM_NOTIFY:
            toolbar.OnNotify(lParam);
            return 0;

        case WM_INITMENUPOPUP:
            editor.OnInitMenuPopup((HMENU)wParam);

            CheckMenuItem((HMENU)wParam,
                ID_TABLE,
                MF_BYCOMMAND |
                (table.GetHandle()
                    ? MF_CHECKED : MF_UNCHECKED));

            return 0;

        case WM_COMMAND:
        {
            int id = LOWORD(wParam);

            if (id >= ID_POINT && id <= ID_CUBE)
            {
                editor.SetType(
                    static_cast<ShapeType>(id - ID_POINT));

                toolbar.SetActive(id);
            }
            else if (id == ID_CLEAR)
            {
                editor.Clear();
                table.Clear();

                if (GetCapture() == hwnd)
                    ReleaseCapture();

                InvalidateRect(hwnd, nullptr, TRUE);
            }
            else if (id == ID_TABLE)
            {
                table.Toggle(hwnd,
                    GetModuleHandleW(nullptr));
            }
            else if (id == ID_EXIT)
            {
                DestroyWindow(hwnd);
            }
            else if (id == ID_ABOUT)
            {
                MessageBoxW(hwnd,
                    L"Лабораторна робота №5\n"
                    L"Олійник Андрій Михайлович\n"
                    L"Група ІМ-51\n"
                    L"Варіант 23\n"
                    L"Singleton Меєрса\n"
                    L"Багатовіконний інтерфейс",
                    L"Про програму", MB_OK);
            }

            return 0;
        }

        case WM_LBUTTONDOWN:
            editor.OnLButtonDown(hwnd,
                GET_X_LPARAM(lParam),
                GET_Y_LPARAM(lParam));
            return 0;

        case WM_MOUSEMOVE:
            editor.OnMouseMove(hwnd,
                GET_X_LPARAM(lParam),
                GET_Y_LPARAM(lParam));
            return 0;

        case WM_LBUTTONUP:
        {
            int oldCount = editor.GetCount();

            editor.OnLButtonUp(hwnd,
                GET_X_LPARAM(lParam),
                GET_Y_LPARAM(lParam));

            if (editor.GetCount() > oldCount)
            {
                const Shape* shape =
                    editor.GetShape(editor.GetCount() - 1);

                if (shape)
                {
                    table.Add(
                        shape->GetName(),
                        shape->GetX1(),
                        shape->GetY1(),
                        shape->GetX2(),
                        shape->GetY2());

                    SaveShape(shape);
                }
            }

            return 0;
        }

        case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            editor.OnPaint(hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_DESTROY:
            table.Close();
            PostQuitMessage(0);
            return 0;
        }

        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
};

Application app;

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg,
    WPARAM wParam, LPARAM lParam)
{
    return app.HandleMessage(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance,
    HINSTANCE, PWSTR, int nCmdShow)
{
    INITCOMMONCONTROLSEX controls = {};
    controls.dwSize = sizeof(controls);
    controls.dwICC = ICC_LISTVIEW_CLASSES |
        ICC_BAR_CLASSES;

    InitCommonControlsEx(&controls);

    WNDCLASSW wc = {};

    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"Lab5Window";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    if (!RegisterClassW(&wc))
        return 0;

    HWND hwnd = CreateWindowW(
        wc.lpszClassName,
        L"Графічний редактор - Лабораторна №5",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, CW_USEDEFAULT,
        900, 600,
        nullptr, nullptr, hInstance, nullptr);

    if (!hwnd)
        return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg = {};

    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        HWND hTable = app.GetTableHandle();

        if (hTable && IsDialogMessageW(hTable, &msg))
            continue;

        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return (int)msg.wParam;
}