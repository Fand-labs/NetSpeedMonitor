#pragma once
#include <windows.h>
#include <string>
#include <mutex>

class Settings;

class OverlayWindow {
public:
    OverlayWindow();
    ~OverlayWindow();

    bool create(HINSTANCE hInst);
    void show();
    void hide();
    bool visible() const { return m_visible; }
    void toggle();

    void setSpeeds(double dlBps, double ulBps);
    void setColors(COLORREF dl, COLORREF ul);
    void setTransparent(bool t);

    void setSettings(Settings* s) { m_settings = s; }
    void setAdjustMode(bool on);
    bool adjustMode() const { return m_adjust; }
    void applySavedPosition(int x, int y, bool has);
    void saveCurrentPosition();

    static std::wstring formatSpeed(double bps);

    int posX() const;
    int posY() const;

private:
    static LRESULT CALLBACK wndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);
    void onPaint(HDC hdc);
    void position();
    void applyStyles();

    HINSTANCE m_hInst = nullptr;
    HWND m_hwnd = nullptr;
    bool m_visible = true;
    std::mutex m_mtx;
    double m_dl = 0, m_ul = 0;
    COLORREF m_colorDl = RGB(56,189,248);
    COLORREF m_colorUl = RGB(167,139,250);
    bool m_transparent = true;
    HFONT m_font = nullptr;
    Settings* m_settings = nullptr;
    bool m_adjust = false;
    bool m_hasSavedPos = false;
    int m_savedX = 0, m_savedY = 0;
};
