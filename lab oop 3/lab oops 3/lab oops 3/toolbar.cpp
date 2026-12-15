#include "toolbar.h"

Toolbar::Toolbar()
{
    hToolbar = nullptr;
}

void Toolbar::Create(HWND hwnd, HINSTANCE hInstance)
{
    INITCOMMONCONTROLSEX icc = {};
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_BAR_CLASSES;
    InitCommonControlsEx(&icc);

    hToolbar = CreateWindowExW(
        0, TOOLBARCLASSNAMEW, nullptr,
        WS_CHILD | WS_VISIBLE | TBSTYLE_FLAT |
        TBSTYLE_TOOLTIPS | CCS_TOP,
        0, 0, 0, 0,
        hwnd, nullptr, hInstance, nullptr);

    SendMessage(hToolbar, TB_BUTTONSTRUCTSIZE,
        sizeof(TBBUTTON), 0);

    SendMessage(hToolbar, TB_SETUNICODEFORMAT,
        TRUE, 0);

    const wchar_t* names[] = {
        L"Крапка",
        L"Лінія",
        L"Прямокутник",
        L"Еліпс"
    };

    TBBUTTON buttons[4] = {};

    for (int i = 0; i < 4; i++)
    {
        buttons[i].iBitmap = I_IMAGENONE;
        buttons[i].idCommand = ID_POINT + i;
        buttons[i].fsState = TBSTATE_ENABLED;
        buttons[i].fsStyle =
            BTNS_CHECKGROUP | BTNS_AUTOSIZE | BTNS_SHOWTEXT;
        buttons[i].iString =
            reinterpret_cast<INT_PTR>(names[i]);
    }

    SendMessageW(hToolbar, TB_ADDBUTTONSW,
        4, reinterpret_cast<LPARAM>(buttons));

    SetActive(ID_POINT);
    Resize();
}

void Toolbar::Resize()
{
    SendMessage(hToolbar, TB_AUTOSIZE, 0, 0);
}

void Toolbar::SetActive(int id)
{
    SendMessage(hToolbar, TB_CHECKBUTTON,
        id, MAKELONG(TRUE, 0));
}

void Toolbar::OnNotify(LPARAM lParam)
{
    NMHDR* header = reinterpret_cast<NMHDR*>(lParam);

    if (header->code != TTN_GETDISPINFOW)
        return;

    NMTTDISPINFOW* info =
        reinterpret_cast<NMTTDISPINFOW*>(lParam);

    switch (header->idFrom)
    {
    case ID_POINT:
        lstrcpyW(info->szText, L"Намалювати крапку");
        break;

    case ID_LINE:
        lstrcpyW(info->szText, L"Намалювати лінію");
        break;

    case ID_RECT:
        lstrcpyW(info->szText, L"Намалювати прямокутник");
        break;

    case ID_ELLIPSE:
        lstrcpyW(info->szText, L"Намалювати еліпс");
        break;
    }
}

HWND Toolbar::GetHandle() const
{
    return hToolbar;
}