#include "SystemTray.h"
#include "resource.h"

SystemTray::SystemTray() {}
SystemTray::~SystemTray() { remove(); if (m_menu) DestroyMenu(m_menu); }

bool SystemTray::create(HINSTANCE hInst, HWND hwnd, UINT callbackMsg) {
    m_hInst = hInst;
    m_hwnd = hwnd;
    m_cbMsg = callbackMsg;
    ZeroMemory(&m_nid, sizeof(m_nid));
    m_nid.cbSize = sizeof(m_nid);
    m_nid.hWnd = hwnd;
    m_nid.uID = 1;
    m_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    m_nid.uCallbackMessage = callbackMsg;
    m_nid.hIcon = LoadIconW(hInst, MAKEINTRESOURCEW(IDI_APPICON));
    if (!m_nid.hIcon) m_nid.hIcon = LoadIconW(nullptr, (LPCWSTR)32512);
    wcscpy_s(m_nid.szTip, L"NetSpeed Monitor");
    m_created = (Shell_NotifyIconW(NIM_ADD, &m_nid) == TRUE);

    m_menu = CreatePopupMenu();
    AppendMenuW(m_menu, MF_STRING, ID_SHOW, L"Mostrar Overlay");
    AppendMenuW(m_menu, MF_STRING, ID_HIDE, L"Ocultar Overlay");
    AppendMenuW(m_menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m_menu, MF_STRING, ID_START, L"Iniciar Monitoramento");
    AppendMenuW(m_menu, MF_STRING, ID_STOP, L"Parar Monitoramento");
    AppendMenuW(m_menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m_menu, MF_STRING, ID_SETTINGS, L"Configuracoes");
    AppendMenuW(m_menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m_menu, MF_STRING, ID_ADJUST, L"Ajustar Posicao (arrastar)");
    AppendMenuW(m_menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m_menu, MF_STRING, ID_EXIT, L"Sair");
    return m_created;
}

void SystemTray::remove() {
    if (m_created) {
        Shell_NotifyIconW(NIM_DELETE, &m_nid);
        m_created = false;
    }
}

void SystemTray::updateTooltip(const std::wstring& text) {
    if (!m_created) return;
    wcsncpy_s(m_nid.szTip, text.c_str(), 127);
    m_nid.uFlags = NIF_TIP;
    Shell_NotifyIconW(NIM_MODIFY, &m_nid);
}

void SystemTray::showContextMenu(HWND hwnd) {
    POINT pt; GetCursorPos(&pt);
    SetForegroundWindow(hwnd);
    TrackPopupMenu(m_menu, TPM_RIGHTBUTTON | TPM_BOTTOMALIGN, pt.x, pt.y, 0, hwnd, nullptr);
    PostMessageW(hwnd, WM_NULL, 0, 0);
}
