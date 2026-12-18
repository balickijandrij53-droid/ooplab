
#include <windows.h>
#include <string>
#include <random>
#include <cstring>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")

constexpr UINT READY = WM_APP + 1;

HWND output;

bool CopyToClipboard(HWND hwnd, const std::wstring& text)
{
    SIZE_T size = (text.size() + 1) * sizeof(wchar_t);

    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, size);
    if (!memory) return false;

    void* data = GlobalLock(memory);

    if (!data)
    {
        GlobalFree(memory);
        return false;
    }

    memcpy(data, text.c_str(), size);
    GlobalUnlock(memory);

    if (!OpenClipboard(hwnd))
    {
        GlobalFree(memory);
        return false;
    }

    EmptyClipboard();

    if (!SetClipboardData(CF_UNICODETEXT, memory))
    {
        CloseClipboard();
        GlobalFree(memory);
        return false;
    }

    CloseClipboard();
    return true;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg,
    WPARAM wp, LPARAM lp)
{
    switch (msg)
    {
    case WM_CREATE:
        output = CreateWindowW(
            L"EDIT", L"",
            WS_CHILD | WS_VISIBLE | WS_BORDER |
            WS_VSCROLL | ES_MULTILINE |
            ES_READONLY | ES_AUTOVSCROLL,
            10, 10, 350, 400,
            hwnd, nullptr,
            GetModuleHandleW(nullptr), nullptr);

        SendMessageW(output, WM_SETFONT,
            (WPARAM)GetStockObject(DEFAULT_GUI_FONT),
            TRUE);

        return 0;

    case WM_COPYDATA:
    {
        auto* cds = reinterpret_cast<COPYDATASTRUCT*>(lp);

        if (!cds || cds->dwData != 1 ||
            cds->cbData != sizeof(long) * 5 ||
            !cds->lpData)
            return FALSE;

        const long* p =
            static_cast<const long*>(cds->lpData);

        long n = p[0];
        long xMin = p[1];
        long xMax = p[2];
        long yMin = p[3];
        long yMax = p[4];

        if (n < 2 || n > 1000 ||
            xMin >= xMax || yMin >= yMax)
            return FALSE;

        std::mt19937 generator(std::random_device{}());

        std::uniform_int_distribution<long>
            randomX(xMin, xMax);

        std::uniform_int_distribution<long>
            randomY(yMin, yMax);

        std::wstring text = L"X\tY\r\n";

        for (long i = 0; i < n; i++)
        {
            long x = randomX(generator);
            long y = randomY(generator);

            text += std::to_wstring(x);
            text += L"\t";
            text += std::to_wstring(y);
            text += L"\r\n";
        }

        SetWindowTextW(output, text.c_str());

        if (CopyToClipboard(hwnd, text))
        {
            PostMessageW((HWND)wp, READY, 0, 0);
        }
        else
        {
            MessageBoxW(hwnd,
                L"\u041F\u043E\u043C\u0438\u043B\u043A\u0430 "
                L"\u0437\u0430\u043F\u0438\u0441\u0443 "
                L"\u0432 \u0431\u0443\u0444\u0435\u0440 "
                L"\u043E\u0431\u043C\u0456\u043D\u0443",
                L"Object2", MB_OK);

            return FALSE;
        }

        ShowWindow(hwnd, SW_SHOWNORMAL);
        return TRUE;
    }

    case WM_SIZE:
        if (output)
            MoveWindow(output, 10, 10,
                LOWORD(lp) > 20 ? LOWORD(lp) - 20 : 0,
                HIWORD(lp) > 20 ? HIWORD(lp) - 20 : 0,
                TRUE);

        return 0;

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
    wc.lpszClassName = L"Lab6Object2";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowW(
        L"Lab6Object2",
        L"Object2 - \u0413\u0435\u043D\u0435\u0440\u0430\u0446\u0456\u044F "
        L"\u043A\u043E\u043E\u0440\u0434\u0438\u043D\u0430\u0442",
        WS_OVERLAPPEDWINDOW,
        30, 240, 380, 470,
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
