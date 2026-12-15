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

    const int size = 24;
    HDC screen = GetDC(hwnd);
    HDC dc = CreateCompatibleDC(screen);
    HBITMAP bitmap = CreateCompatibleBitmap(screen, size * 4, size);
    ReleaseDC(hwnd, screen);

    HGDIOBJ oldBitmap = SelectObject(dc, bitmap);
    RECT area = { 0, 0, size * 4, size };
    FillRect(dc, &area, (HBRUSH)GetStockObject(WHITE_BRUSH));

    HPEN pen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    HGDIOBJ oldPen = SelectObject(dc, pen);
    HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(BLACK_BRUSH));
    Ellipse(dc, 9, 9, 15, 15);

    SelectObject(dc, GetStockObject(NULL_BRUSH));
    MoveToEx(dc, 28, 19, nullptr);
    LineTo(dc, 43, 4);
    Rectangle(dc, 52, 5, 68, 19);
    Ellipse(dc, 76, 5, 92, 19);

    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    SelectObject(dc, oldBitmap);
    DeleteObject(pen);
    DeleteDC(dc);

    SendMessage(hToolbar, TB_SETBITMAPSIZE, 0, MAKELONG(size, size));
    TBADDBITMAP images = {};
    images.hInst = nullptr;
    images.nID = reinterpret_cast<UINT_PTR>(bitmap);
    int firstImage = (int)SendMessage(hToolbar, TB_ADDBITMAP, 4,
        reinterpret_cast<LPARAM>(&images));

    TBBUTTON buttons[4] = {};
    for (int i = 0; i < 4; i++)
    {
        buttons[i].iBitmap = firstImage + i;
        buttons[i].idCommand = ID_POINT + i;
        buttons[i].fsState = TBSTATE_ENABLED;
        buttons[i].fsStyle = BTNS_CHECKGROUP;
        buttons[i].iString = -1;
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