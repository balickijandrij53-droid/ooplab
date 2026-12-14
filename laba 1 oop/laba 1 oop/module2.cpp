#include "module2.h"

static INT_PTR CALLBACK TextDialog(HWND hDlg, UINT msg,
    WPARAM wParam, LPARAM lParam)
{
    static wchar_t* result;

    switch (msg)
    {
    case WM_INITDIALOG:
        result = reinterpret_cast<wchar_t*>(lParam);
        return TRUE;

    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDOK:
            GetDlgItemTextW(hDlg, 1002, result, 256);
            EndDialog(hDlg, 1);
            return TRUE;

        case IDCANCEL:
            EndDialog(hDlg, 0);
            return TRUE;
        }
        break;

    case WM_CLOSE:
        EndDialog(hDlg, 0);
        return TRUE;
    }

    return FALSE;
}

int Func_MOD2(HWND hWnd, wchar_t* text)
{
    return DialogBoxParamW(
        GetModuleHandleW(nullptr),
        MAKEINTRESOURCEW(102),
        hWnd,
        TextDialog,
        (LPARAM)text
    ) == 1;
}