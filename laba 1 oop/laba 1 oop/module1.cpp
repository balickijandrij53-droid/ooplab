#include "module1.h"

static INT_PTR CALLBACK GroupDialog(HWND hDlg, UINT msg,
    WPARAM wParam, LPARAM lParam)
{
    static wchar_t* result;

    switch (msg)
    {
    case WM_INITDIALOG:
        result = reinterpret_cast<wchar_t*>(lParam);

        SendDlgItemMessageW(hDlg, 1001, LB_ADDSTRING,
            0, (LPARAM)L"IM-51");
        SendDlgItemMessageW(hDlg, 1001, LB_ADDSTRING,
            0, (LPARAM)L"IM-52");
        SendDlgItemMessageW(hDlg, 1001, LB_ADDSTRING,
            0, (LPARAM)L"IM-53");

        SendDlgItemMessageW(hDlg, 1001, LB_SETCURSEL, 0, 0);
        return TRUE;

    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDOK:
        {
            LRESULT index = SendDlgItemMessageW(
                hDlg, 1001, LB_GETCURSEL, 0, 0);

            if (index == LB_ERR)
                return TRUE;

            SendDlgItemMessageW(hDlg, 1001, LB_GETTEXT,
                index, (LPARAM)result);

            EndDialog(hDlg, 1);
            return TRUE;
        }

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

int Func_MOD1(HWND hWnd, wchar_t* text)
{
    return DialogBoxParamW(
        GetModuleHandleW(nullptr),
        MAKEINTRESOURCEW(101),
        hWnd,
        GroupDialog,
        (LPARAM)text
    ) == 1;
}