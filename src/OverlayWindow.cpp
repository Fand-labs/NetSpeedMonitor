#include "OverlayWindow.h"
#include "Settings.h"
#include <cmath>

static const COLORREF KEY_COLOR = RGB(1,1,1);

OverlayWindow::OverlayWindow() {}
OverlayWindow::~OverlayWindow() {
    if (m_hwnd) KillTimer(m_hwnd, 1);
    if (m_font) DeleteObject(m_font);
    if (m_hwnd) DestroyWindow(m_hwnd);
}

bool OverlayWindow::create(HINSTANCE hInst) {
    m_hInst = hInst;
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = wndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = L"NetSpeedOverlay";
    RegisterClassExW(&wc);

    int dpi = 96;
    HDC hdc = GetDC(nullptr);
    if (hdc) { dpi = GetDeviceCaps(hdc, LOGPIXELSY); ReleaseDC(nullptr, hdc); }
    int fontH = MulDiv(16, dpi, 96);

    DWORD exStyle = WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE;
    m_hwnd = CreateWindowExW(
        exStyle,
        L"NetSpeedOverlay", L"NetSpeedOverlay",
        WS_POPUP,
        0, 0, 260, 60,
        nullptr, nullptr, hInst, this);
    if (!m_hwnd) return false;
    SetWindowLongPtrW(m_hwnd, GWLP_USERDATA, (LONG_PTR)this);

    m_font = CreateFontW(fontH, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

    SetLayeredWindowAttributes(m_hwnd, KEY_COLOR, 255, LWA_COLORKEY);
    SetTimer(m_hwnd, 1, 1000, nullptr);
    position();
    ShowWindow(m_hwnd, SW_SHOWNOACTIVATE);
    m_visible = true;
    return true;
}

void OverlayWindow::applyStyles() {
    if (!m_hwnd) return;
    DWORD ex = GetWindowLongW(m_hwnd, GWL_EXSTYLE);
    if (m_adjust) {
        ex &= ~WS_EX_TRANSPARENT;
    } else {
        ex |= WS_EX_TRANSPARENT;
    }
    ex |= WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED;
    SetWindowLongW(m_hwnd, GWL_EXSTYLE, ex);
    SetLayeredWindowAttributes(m_hwnd, KEY_COLOR, 255, LWA_COLORKEY);
}

void OverlayWindow::position() {
    if (!m_hwnd) return;
    int dpi = 96;
    HDC hdc = GetDC(nullptr);
    if (hdc) { dpi = GetDeviceCaps(hdc, LOGPIXELSY); ReleaseDC(nullptr, hdc); }
    int margin = MulDiv(12, dpi, 96);
    int w = MulDiv(220, dpi, 96);
    int h = MulDiv(46, dpi, 96);
    RECT work{}; SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    int taskbarH = screenH - work.bottom;
    if (taskbarH < MulDiv(24, dpi, 96)) taskbarH = MulDiv(48, dpi, 96);

    int x, y;
    if (m_hasSavedPos) {
        x = m_savedX;
        y = m_savedY;
    } else {
        int rightGap = MulDiv(260, dpi, 96);
        x = work.right - w - margin - rightGap;
        if (x < work.left + margin) x = work.left + margin;
        y = work.bottom + (taskbarH - h) / 2;
        if (y < work.bottom) y = work.bottom + margin;
    }
    SetWindowPos(m_hwnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

void OverlayWindow::applySavedPosition(int x, int y, bool has) {
    m_hasSavedPos = has;
    m_savedX = x; m_savedY = y;
    if (has) {
        SetWindowPos(m_hwnd, HWND_TOPMOST, x, y, 0, 0, SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    } else {
        position();
    }
}

void OverlayWindow::saveCurrentPosition() {
    if (!m_hwnd) return;
    RECT rc; GetWindowRect(m_hwnd, &rc);
    m_savedX = rc.left; m_savedY = rc.top;
    m_hasSavedPos = true;
    if (m_settings) m_settings->savePosition(m_savedX, m_savedY);
}

void OverlayWindow::setAdjustMode(bool on) {
    m_adjust = on;
    applyStyles();
    if (!on) {
        saveCurrentPosition();
    }
    if (m_hwnd) InvalidateRect(m_hwnd, nullptr, FALSE);
}

int OverlayWindow::posX() const {
    if (!m_hwnd) return m_savedX;
    RECT rc; GetWindowRect(m_hwnd, &rc); return rc.left;
}
int OverlayWindow::posY() const {
    if (!m_hwnd) return m_savedY;
    RECT rc; GetWindowRect(m_hwnd, &rc); return rc.top;
}

void OverlayWindow::show() {
    if (!m_hwnd) return;
    m_visible = true;
    ShowWindow(m_hwnd, SW_SHOWNOACTIVATE);
    position();
}
void OverlayWindow::hide() {
    if (!m_hwnd) return;
    m_visible = false;
    ShowWindow(m_hwnd, SW_HIDE);
}
void OverlayWindow::toggle() {
    if (m_visible) hide(); else show();
}

void OverlayWindow::setSpeeds(double dl, double ul) {
    {
        std::lock_guard<std::mutex> lk(m_mtx);
        m_dl = dl; m_ul = ul;
    }
    if (m_hwnd) InvalidateRect(m_hwnd, nullptr, FALSE);
}

void OverlayWindow::setColors(COLORREF dl, COLORREF ul) {
    m_colorDl = dl; m_colorUl = ul;
    if (m_hwnd) InvalidateRect(m_hwnd, nullptr, FALSE);
}

void OverlayWindow::setTransparent(bool t) {
    m_transparent = t;
    if (!m_hwnd) return;
    if (t) SetLayeredWindowAttributes(m_hwnd, KEY_COLOR, 255, LWA_COLORKEY);
    else SetLayeredWindowAttributes(m_hwnd, 0, 255, LWA_ALPHA);
    InvalidateRect(m_hwnd, nullptr, FALSE);
}

LRESULT CALLBACK OverlayWindow::wndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    OverlayWindow* self = (OverlayWindow*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            if (self) self->onPaint(hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_NCHITTEST: {
            if (self && self->m_adjust) return HTCAPTION;
            return HTTRANSPARENT;
        }
        case WM_TIMER: {
            if (self && self->m_hwnd) {
                SetWindowPos(self->m_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                    SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
            }
            return 0;
        }
        case WM_EXITSIZEMOVE: {
            if (self) self->saveCurrentPosition();
            return 0;
        }
        case WM_MOVE: {
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void OverlayWindow::onPaint(HDC hdc) {
    RECT rc; GetClientRect(m_hwnd, &rc);
    HBRUSH br = CreateSolidBrush(KEY_COLOR);
    FillRect(hdc, &rc, br);
    DeleteObject(br);

    double dl, ul;
    {
        std::lock_guard<std::mutex> lk(m_mtx);
        dl = m_dl; ul = m_ul;
    }
    COLORREF cdl = m_colorDl, cul = m_colorUl;

    if (m_font) SelectObject(hdc, m_font);
    SetBkMode(hdc, TRANSPARENT);
    int dpi = 96;
    HDC h = GetDC(nullptr);
    if (h) { dpi = GetDeviceCaps(h, LOGPIXELSY); ReleaseDC(nullptr, h); }
    int lineH = MulDiv(20, dpi, 96);
    int x = MulDiv(8, dpi, 96);
    int y = MulDiv(2, dpi, 96);

    std::wstring s1 = L"\u2193 " + formatSpeed(dl);
    SetTextColor(hdc, cdl);
    TextOutW(hdc, x, y, s1.c_str(), (int)s1.size());

    std::wstring s2 = L"\u2191 " + formatSpeed(ul);
    SetTextColor(hdc, cul);
    TextOutW(hdc, x, y + lineH, s2.c_str(), (int)s2.size());

    if (m_adjust) {
        // draw border to indicate adjust mode
        HPEN pen = CreatePen(PS_DOT, 1, RGB(255,255,255));
        HGDIOBJ old = SelectObject(hdc, pen);
        Rectangle(hdc, 0, 0, rc.right-1, rc.bottom-1);
        SelectObject(hdc, old);
        DeleteObject(pen);
    }
}

std::wstring OverlayWindow::formatSpeed(double bps) {
    const wchar_t* units[] = { L"B/s", L"KB/s", L"MB/s", L"GB/s" };
    int idx = 0;
    double v = bps;
    while (v >= 1024.0 && idx < 3) { v /= 1024.0; idx++; }
    wchar_t buf[64];
    if (idx == 0) {
        swprintf(buf, 64, L"%.0f %s", v, units[idx]);
    } else if (v >= 100) {
        swprintf(buf, 64, L"%.0f %s", v, units[idx]);
    } else if (v >= 10) {
        swprintf(buf, 64, L"%.1f %s", v, units[idx]);
    } else {
        swprintf(buf, 64, L"%.2f %s", v, units[idx]);
    }
    std::wstring s = buf;
    for (auto& ch : s) if (ch == L'.') ch = L',';
    return s;
}
