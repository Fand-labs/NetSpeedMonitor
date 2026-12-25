#pragma once
#include <windows.h>
#include <string>
#include "NetworkMonitor.h"
#include "OverlayWindow.h"

class Settings {
public:
    Settings(NetworkMonitor& nm, OverlayWindow& ow);
    void load();
    void save();
    void show(HINSTANCE hInst, HWND parent);
    void applyAutoStart(bool enable);
    void savePosition(int x, int y);
    void loadPosition(int& x, int& y, bool& has);

    int intervalMs() const { return m_interval; }
    bool transparent() const { return m_transparent; }
    COLORREF colorDl() const { return m_colorDl; }
    COLORREF colorUl() const { return m_colorUl; }
    DWORD manualIface() const { return m_manualIface; }
    bool startup() const { return m_startup; }

private:
    static INT_PTR CALLBACK dlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp);
    void populate(HWND h);
    void apply(HWND h);

    NetworkMonitor& m_nm;
    OverlayWindow& m_ow;
    std::wstring m_path;

    int m_interval = 1000;
    bool m_transparent = true;
    COLORREF m_colorDl = RGB(56,189,248);
    COLORREF m_colorUl = RGB(167,139,250);
    DWORD m_manualIface = 0;
    bool m_startup = false;
};
