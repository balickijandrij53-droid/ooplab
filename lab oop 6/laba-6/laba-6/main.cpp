
#include <windows.h>
#include <string>
#include <cwchar>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")

constexpr UINT READY = WM_APP + 1;
constexpr UINT DRAW = WM_APP + 2;

HWND edits[5];
HWND dialogWindow;
long params[5];

HWND StartObject(const wchar_t* cls, const wchar_t* exe)
{
    HWND other = FindWindowW(cls, nullptr);
    if (other) return other;

    wchar_t path[MAX_PATH];
    GetModuleFileNameW(nullptr, path, MAX_PATH);

    std::wstring file = path;
    file.resize(file.find_last_of(L"\\") + 1);
    file += exe;

    STARTUPINFOW si = {};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi = {};

    if (!CreateProcessW(file.c_str(), nullptr,
        nullptr, nullptr, FALSE, 0,
        nullptr, nullptr, &si, &pi))
        return nullptr;

    WaitForInputIdle(pi.hProcess, 3000);

    for (int i = 0; i < 100; i++)
    {
        other = FindWindowW(cls, nullptr);
        if (other) break;
        Sleep(30);
    }

    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return other;
}

LRESULT CALLBACK InputProc(HWND hwnd, UINT msg,
    WPARAM wp, LPARAM lp)
{
    switch (msg)
    {
    case WM_CREATE:
    {
        const wchar_t* labels[] = {
            L"\u041A\u0456\u043B\u044C\u043A\u0456\u0441\u0442\u044C \u0442\u043E\u0447\u043E\u043A",
            L"X min", L"X max",
            L"Y min", L"Y max"
        };

        const wchar_t* values[] = {
            L"20", L"0", L"100", L"0", L"100"
        };

        for (int i = 0; i < 5; i++)
        {
            CreateWindowW(L"STATIC", labels[i],
                WS_CHILD | WS_VISIBLE,
                20, 20 + i * 40, 150, 25,
                hwnd, nullptr, nullptr, nullptr);

            edits[i] = CreateWindowW(
                L"EDIT", values[i],
                WS_CHILD | WS_VISIBLE | WS_BORDER,
                175, 20 + i * 40, 120, 25,
                hwnd, nullptr, nullptr, nullptr);
        }

        CreateWindowW(L"BUTTON",
            L"\u0412\u0438\u043A\u043E\u043D\u0430\u0442\u0438",
            WS_CHILD | WS_VISIBLE,
            90, 230, 140, 35,
            hwnd, (HMENU)1, nullptr, nullptr);

        return 0;
    }

    case WM_COMMAND:
        if (LOWORD(wp) == 1)
        {
            for (int i = 0; i < 5; i++)
            {
                wchar_t buf[64];
                GetWindowTextW(edits[i], buf, 64);

                wchar_t* end;
                params[i] = wcstol(buf, &end, 10);

                if (end == buf || *end != 0)
                {
                    MessageBoxW(hwnd,
                        L"\u0412\u0432\u0435\u0434\u0456\u0442\u044C \u0446\u0456\u043B\u0456 \u0447\u0438\u0441\u043B\u0430.",
                        L"\u041F\u043E\u043C\u0438\u043B\u043A\u0430",
                        MB_OK);
                    return 0;
                }
            }

            if (params[0] < 2 || params[0] > 1000 ||
                params[1] >= params[2] ||
                params[3] >= params[4])
            {
                MessageBoxW(hwnd,
                    L"\u041F\u0435\u0440\u0435\u0432\u0456\u0440\u0442\u0435 \u043F\u0430\u0440\u0430\u043C\u0435\u0442\u0440\u0438.",
                    L"\u041F\u043E\u043C\u0438\u043B\u043A\u0430",
                    MB_OK);
                return 0;
            }

            HWND owner = GetWindow(hwnd, GW_OWNER);
            DestroyWindow(hwnd);
            PostMessageW(owner, WM_APP + 3, 0, 0);
        }
        return 0;

    case WM_DESTROY:
        dialogWindow = nullptr;
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wp, lp);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg,
    WPARAM wp, LPARAM lp)
{
    switch (msg)
    {
    case WM_CREATE:
    {
        HMENU menu = CreateMenu();

        AppendMenuW(menu, MF_STRING, 101,
            L"\u0412\u0438\u043A\u043E\u043D\u0430\u0442\u0438");

        AppendMenuW(menu, MF_STRING, 102,
            L"\u0412\u0438\u0445\u0456\u0434");

        SetMenu(hwnd, menu);
        return 0;
    }

    case WM_COMMAND:
        if (LOWORD(wp) == 101)
        {
            if (!dialogWindow)
                dialogWindow = CreateWindowW(
                    L"Lab6Input",
                    L"\u0412\u0432\u0435\u0434\u0435\u043D\u043D\u044F \u043F\u0430\u0440\u0430\u043C\u0435\u0442\u0440\u0456\u0432",
                    WS_OVERLAPPED | WS_CAPTION |
                    WS_SYSMENU | WS_VISIBLE,
                    100, 150, 340, 320,
                    hwnd, nullptr,
                    GetModuleHandleW(nullptr), nullptr);
            else
                SetForegroundWindow(dialogWindow);
        }

        if (LOWORD(wp) == 102)
            DestroyWindow(hwnd);

        return 0;

    case WM_APP + 3:
    {
        HWND other = StartObject(
            L"Lab6Object2", L"Object2.exe");

        if (!other)
        {
            MessageBoxW(hwnd,
                L"\u041D\u0435 \u0432\u0434\u0430\u043B\u043E\u0441\u044F \u0437\u0430\u043F\u0443\u0441\u0442\u0438\u0442\u0438 Object2",
                L"\u041F\u043E\u043C\u0438\u043B\u043A\u0430",
                MB_OK);
            return 0;
        }

        COPYDATASTRUCT cds = {};
        cds.dwData = 1;
        cds.cbData = sizeof(params);
        cds.lpData = params;

        SendMessageW(other, WM_COPYDATA,
            (WPARAM)hwnd, (LPARAM)&cds);

        return 0;
    }

    case READY:
    {
        HWND other = StartObject(
            L"Lab6Object3", L"Object3.exe");

        if (other)
            PostMessageW(other, DRAW, 0, 0);
        else
            MessageBoxW(hwnd,
                L"\u041D\u0435 \u0432\u0434\u0430\u043B\u043E\u0441\u044F \u0437\u0430\u043F\u0443\u0441\u0442\u0438\u0442\u0438 Object3",
                L"\u041F\u043E\u043C\u0438\u043B\u043A\u0430",
                MB_OK);

        return 0;
    }

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);

        const wchar_t* text =
            L"\u041B\u0430\u0431\u043E\u0440\u0430\u0442\u043E\u0440\u043D\u0430 \u0440\u043E\u0431\u043E\u0442\u0430 \u21166";

        TextOutW(dc, 20, 25, text, lstrlenW(text));

        text =
            L"\u041E\u0431\u0435\u0440\u0456\u0442\u044C \u043F\u0443\u043D\u043A\u0442 \u043C\u0435\u043D\u044E \u0412\u0438\u043A\u043E\u043D\u0430\u0442\u0438.";

        TextOutW(dc, 20, 60, text, lstrlenW(text));

        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_DESTROY:
    {
        HWND a = FindWindowW(L"Lab6Object2", nullptr);
        HWND b = FindWindowW(L"Lab6Object3", nullptr);

        if (a) PostMessageW(a, WM_CLOSE, 0, 0);
        if (b) PostMessageW(b, WM_CLOSE, 0, 0);

        PostQuitMessage(0);
        return 0;
    }
    }

    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI wWinMain(HINSTANCE instance,
    HINSTANCE, PWSTR, int show)
{
    WNDCLASSW wc = {};
    wc.hInstance = instance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    wc.lpfnWndProc = InputProc;
    wc.lpszClassName = L"Lab6Input";
    RegisterClassW(&wc);

    wc.lpfnWndProc = WndProc;
    wc.lpszClassName = L"Lab6Manager";
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowW(
        L"Lab6Manager",
        L"Lab6 - \u041C\u0435\u043D\u0435\u0434\u0436\u0435\u0440",
        WS_OVERLAPPEDWINDOW,
        30, 30, 480, 200,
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
