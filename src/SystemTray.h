#pragma once
#include <windows.h>
#include <shellapi.h>
#include <functional>
#include <string>

class SystemTray {
public:
    SystemTray();
    ~SystemTray();

    bool create(HINSTANCE hInst, HWND hwnd, UINT callbackMsg);
    void remove();
    void updateTooltip(const std::wstring& text);

    using CommandHandler = std::function<void(UINT id)>;
    void setCommandHandler(CommandHandler h) { m_handler = h; }

    // menu command ids
    static const UINT ID_SHOW = 1001;
    static const UINT ID_HIDE = 1002;
    static const UINT ID_START = 1003;
    static const UINT ID_STOP = 1004;
    static const UINT ID_SETTINGS = 1005;
    static const UINT ID_EXIT = 1006;
    static const UINT ID_ADJUST = 1007;

    void showContextMenu(HWND hwnd);

private:
    NOTIFYICONDATAW m_nid{};
    bool m_created = false;
    HINSTANCE m_hInst = nullptr;
    HWND m_hwnd = nullptr;
    UINT m_cbMsg = 0;
    CommandHandler m_handler;
    HMENU m_menu = nullptr;
};
