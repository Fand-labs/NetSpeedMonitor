#include "Settings.h"
#include "resource.h"

static Settings* g_settings = nullptr;

Settings::Settings(NetworkMonitor& nm, OverlayWindow& ow) : m_nm(nm), m_ow(ow) {
    wchar_t buf[MAX_PATH];
    GetEnvironmentVariableW(L"APPDATA", buf, MAX_PATH);
    std::wstring dir = std::wstring(buf) + L"\\NetSpeedMonitor";
    CreateDirectoryW(dir.c_str(), nullptr);
    m_path = dir + L"\\config.ini";
}

static std::wstring readIni(const std::wstring& path, const wchar_t* key, const wchar_t* def) {
    wchar_t buf[256];
    GetPrivateProfileStringW(L"NetSpeed", key, def, buf, 256, path.c_str());
    return buf;
}

static COLORREF hexToColor(const std::wstring& s) {
    unsigned long v = wcstoul(s.c_str(), nullptr, 16);
    return RGB((v >> 16) & 0xff, (v >> 8) & 0xff, v & 0xff);
}

static std::wstring colorToHex(COLORREF c) {
    wchar_t buf[16];
    swprintf(buf, 16, L"%02x%02x%02x", GetRValue(c), GetGValue(c), GetBValue(c));
    return buf;
}

void Settings::load() {
    m_interval = _wtoi(readIni(m_path, L"Interval", L"1000").c_str());
    if (m_interval < 200) m_interval = 1000;
    m_transparent = readIni(m_path, L"Transparent", L"1") == L"1";
    m_colorDl = hexToColor(readIni(m_path, L"ColorDl", L"38bdf8"));
    m_colorUl = hexToColor(readIni(m_path, L"ColorUl", L"a78bfa"));
    m_manualIface = (DWORD)_wtoi(readIni(m_path, L"Interface", L"0").c_str());
    m_startup = readIni(m_path, L"Startup", L"0") == L"1";
    m_nm.setUpdateIntervalMs(m_interval);
    m_nm.setManualInterface(m_manualIface);
    m_ow.setColors(m_colorDl, m_colorUl);
    m_ow.setTransparent(m_transparent);
    if (m_startup) applyAutoStart(true);
}

void Settings::savePosition(int x, int y) {
    wchar_t buf[64];
    swprintf(buf, 64, L"%d", x);
    WritePrivateProfileStringW(L"NetSpeed", L"PosX", buf, m_path.c_str());
    swprintf(buf, 64, L"%d", y);
    WritePrivateProfileStringW(L"NetSpeed", L"PosY", buf, m_path.c_str());
    WritePrivateProfileStringW(L"NetSpeed", L"HasPos", L"1", m_path.c_str());
}

void Settings::loadPosition(int& x, int& y, bool& has) {
    has = readIni(m_path, L"HasPos", L"0") == L"1";
    x = _wtoi(readIni(m_path, L"PosX", L"0").c_str());
    y = _wtoi(readIni(m_path, L"PosY", L"0").c_str());
}

void Settings::save() {
    wchar_t buf[64];
    swprintf(buf, 64, L"%d", m_interval);
    WritePrivateProfileStringW(L"NetSpeed", L"Interval", buf, m_path.c_str());
    WritePrivateProfileStringW(L"NetSpeed", L"Transparent", m_transparent ? L"1" : L"0", m_path.c_str());
    std::wstring h1 = colorToHex(m_colorDl);
    WritePrivateProfileStringW(L"NetSpeed", L"ColorDl", h1.c_str(), m_path.c_str());
    std::wstring h2 = colorToHex(m_colorUl);
    WritePrivateProfileStringW(L"NetSpeed", L"ColorUl", h2.c_str(), m_path.c_str());
    swprintf(buf, 64, L"%u", m_manualIface);
    WritePrivateProfileStringW(L"NetSpeed", L"Interface", buf, m_path.c_str());
    WritePrivateProfileStringW(L"NetSpeed", L"Startup", m_startup ? L"1" : L"0", m_path.c_str());
}

void Settings::applyAutoStart(bool enable) {
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, KEY_SET_VALUE, &hKey) == ERROR_SUCCESS) {
        if (enable) {
            wchar_t exe[MAX_PATH]; GetModuleFileNameW(nullptr, exe, MAX_PATH);
            RegSetValueExW(hKey, L"NetSpeedMonitor", 0, REG_SZ, (BYTE*)exe, (DWORD)((wcslen(exe)+1)*sizeof(wchar_t)));
        } else {
            RegDeleteValueW(hKey, L"NetSpeedMonitor");
        }
        RegCloseKey(hKey);
    }
}

void Settings::show(HINSTANCE hInst, HWND parent) {
    g_settings = this;
    DialogBoxParamW(hInst, MAKEINTRESOURCEW(IDD_SETTINGS), parent, dlgProc, (LPARAM)this);
    g_settings = nullptr;
}

void Settings::populate(HWND h) {
    HWND cb = GetDlgItem(h, IDC_IFACE);
    SendMessageW(cb, CB_RESETCONTENT, 0, 0);
    SendMessageW(cb, CB_ADDSTRING, 0, (LPARAM)L"Automatico");
    auto ifs = m_nm.listInterfaces();
    int sel = 0;
    for (auto& ifc : ifs) {
        std::wstring label = ifc.name + L" (" + ifc.type + L")";
        int i = (int)SendMessageW(cb, CB_ADDSTRING, 0, (LPARAM)label.c_str());
        SendMessageW(cb, CB_SETITEMDATA, i, ifc.index);
        if (ifc.index == m_manualIface && m_manualIface != 0) sel = i;
    }
    SendMessageW(cb, CB_SETCURSEL, sel, 0);

    wchar_t buf[64];
    swprintf(buf, 64, L"%d", m_interval);
    SetWindowTextW(GetDlgItem(h, IDC_INTERVAL), buf);
    CheckDlgButton(h, IDC_TRANSP, m_transparent ? BST_CHECKED : BST_UNCHECKED);
    CheckDlgButton(h, IDC_STARTUP, m_startup ? BST_CHECKED : BST_UNCHECKED);
    std::wstring h1 = colorToHex(m_colorDl);
    SetWindowTextW(GetDlgItem(h, IDC_COLOR_DL), h1.c_str());
    std::wstring h2 = colorToHex(m_colorUl);
    SetWindowTextW(GetDlgItem(h, IDC_COLOR_UL), h2.c_str());
}

void Settings::apply(HWND h) {
    HWND cb = GetDlgItem(h, IDC_IFACE);
    int sel = (int)SendMessageW(cb, CB_GETCURSEL, 0, 0);
    if (sel <= 0) m_manualIface = 0;
    else m_manualIface = (DWORD)SendMessageW(cb, CB_GETITEMDATA, sel, 0);

    wchar_t buf[64];
    GetWindowTextW(GetDlgItem(h, IDC_INTERVAL), buf, 64);
    m_interval = _wtoi(buf);
    if (m_interval < 200) m_interval = 200;
    m_transparent = (IsDlgButtonChecked(h, IDC_TRANSP) == BST_CHECKED);
    m_startup = (IsDlgButtonChecked(h, IDC_STARTUP) == BST_CHECKED);
    GetWindowTextW(GetDlgItem(h, IDC_COLOR_DL), buf, 64);
    m_colorDl = hexToColor(buf);
    GetWindowTextW(GetDlgItem(h, IDC_COLOR_UL), buf, 64);
    m_colorUl = hexToColor(buf);

    m_nm.setUpdateIntervalMs(m_interval);
    m_nm.setManualInterface(m_manualIface);
    m_ow.setColors(m_colorDl, m_colorUl);
    m_ow.setTransparent(m_transparent);
    applyAutoStart(m_startup);
    save();
}

INT_PTR CALLBACK Settings::dlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    Settings* s = (Settings*)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (msg == WM_INITDIALOG) {
        s = (Settings*)lp;
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)s);
        if (s) s->populate(h);
        return TRUE;
    }
    if (!s) return FALSE;
    switch (msg) {
        case WM_COMMAND:
            if (LOWORD(wp) == IDC_OK) { s->apply(h); EndDialog(h, IDOK); return TRUE; }
            if (LOWORD(wp) == IDC_CANCEL) { EndDialog(h, IDCANCEL); return TRUE; }
            break;
    }
    return FALSE;
}
