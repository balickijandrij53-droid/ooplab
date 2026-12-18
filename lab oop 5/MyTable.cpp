#include "MyTable.h"

#pragma comment(lib, "comctl32.lib")

#define IDD_SHAPE_TABLE 501
#define IDC_SHAPE_LIST 502

void MyTable::Open(HWND parent, HINSTANCE instance)
{
    if (hDialog)
    {
        ShowWindow(hDialog, SW_SHOW);
        SetForegroundWindow(hDialog);
        return;
    }

    hDialog = CreateDialogParamW(
        instance,
        MAKEINTRESOURCEW(IDD_SHAPE_TABLE),
        parent,
        DialogProc,
        reinterpret_cast<LPARAM>(this));

    if (hDialog)
        ShowWindow(hDialog, SW_SHOW);
}

void MyTable::Close()
{
    if (hDialog)
        DestroyWindow(hDialog);
}

void MyTable::Toggle(HWND parent, HINSTANCE instance)
{
    if (hDialog)
        Close();
    else
        Open(parent, instance);
}

HWND MyTable::GetHandle() const
{
    return hDialog;
}

void MyTable::InitColumns()
{
    if (!hList)
        return;

    ListView_SetExtendedListViewStyle(
        hList,
        LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    const wchar_t* names[] =
    {
        L"Фігура", L"X1", L"Y1", L"X2", L"Y2"
    };

    int widths[] = { 160, 55, 55, 55, 55 };

    for (int i = 0; i < 5; i++)
    {
        LVCOLUMNW column = {};
        column.mask = LVCF_TEXT | LVCF_WIDTH;
        column.cx = widths[i];
        column.pszText =
            const_cast<wchar_t*>(names[i]);

        SendMessageW(hList, LVM_INSERTCOLUMNW,
            i, reinterpret_cast<LPARAM>(&column));
    }
}

void MyTable::InsertRow(const Row& row)
{
    if (!hList)
        return;

    LVITEMW item = {};
    item.mask = LVIF_TEXT;
    item.iItem = ListView_GetItemCount(hList);
    item.pszText =
        const_cast<wchar_t*>(row.name.c_str());

    int index = static_cast<int>(
        SendMessageW(hList, LVM_INSERTITEMW,
            0, reinterpret_cast<LPARAM>(&item)));

    if (index < 0)
        return;

    int values[] =
    {
        row.x1, row.y1, row.x2, row.y2
    };

    for (int i = 0; i < 4; i++)
    {
        std::wstring value =
            std::to_wstring(values[i]);

        LVITEMW subItem = {};
        subItem.iSubItem = i + 1;
        subItem.pszText = &value[0];

        SendMessageW(hList, LVM_SETITEMTEXTW,
            index, reinterpret_cast<LPARAM>(&subItem));
    }

    ListView_EnsureVisible(hList, index, FALSE);
}

void MyTable::Add(const wchar_t* name,
    int x1, int y1, int x2, int y2)
{
    Row row = { name, x1, y1, x2, y2 };

    rows.push_back(row);
    InsertRow(row);
}

void MyTable::Refresh()
{
    if (!hList)
        return;

    ListView_DeleteAllItems(hList);

    for (const Row& row : rows)
        InsertRow(row);
}

void MyTable::Clear()
{
    rows.clear();

    if (hList)
        ListView_DeleteAllItems(hList);
}

INT_PTR CALLBACK MyTable::DialogProc(
    HWND hwnd, UINT msg,
    WPARAM wParam, LPARAM lParam)
{
    MyTable* table = reinterpret_cast<MyTable*>(
        GetWindowLongPtrW(hwnd, DWLP_USER));

    switch (msg)
    {
    case WM_INITDIALOG:
        table = reinterpret_cast<MyTable*>(lParam);

        SetWindowLongPtrW(hwnd, DWLP_USER,
            reinterpret_cast<LONG_PTR>(table));

        table->hDialog = hwnd;
        table->hList = GetDlgItem(hwnd, IDC_SHAPE_LIST);

        table->InitColumns();
        table->Refresh();

        return TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDCANCEL)
        {
            DestroyWindow(hwnd);
            return TRUE;
        }
        break;

    case WM_CLOSE:
        DestroyWindow(hwnd);
        return TRUE;

    case WM_DESTROY:
        if (table)
        {
            table->hDialog = nullptr;
            table->hList = nullptr;
        }
        return TRUE;
    }

    return FALSE;
}