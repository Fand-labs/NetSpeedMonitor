#include <windows.h>
#include <string>
#include "resource.h"
#include "NetworkMonitor.h"
#include "OverlayWindow.h"
#include "SystemTray.h"
#include "Settings.h"
#include "NetworkInterface.h"

static const UINT WM_TRAY = WM_APP + 1;

struct AppState {
    HINSTANCE hInst = nullptr;
    HWND hiddenWnd = nullptr;
    OverlayWindow* overlay = nullptr;
    SystemTray* tray = nullptr;
    NetworkMonitor* monitor = nullptr;
    Settings* settings = nullptr;
    bool monitoring = false;
};

static AppState g;

static void startMonitoring() {
    if (!g.monitor) return;
    if (g.monitoring) return;
    g.monitor->start();
    g.monitoring = true;
    if (g.tray) {
        // update menu items enabled state? keep simple
    }
}
static void stopMonitoring() {
    if (!g.monitor) return;
    if (!g.monitoring) return;
    g.monitor->stop();
    g.monitoring = false;
    if (g.overlay) g.overlay->setSpeeds(0,0);
}

static void exitApp() {
    stopMonitoring();
    if (g.tray) { g.tray->remove(); }
    if (g.overlay) { delete g.overlay; g.overlay = nullptr; }
    if (g.hiddenWnd) DestroyWindow(g.hiddenWnd);
    PostQuitMessage(0);
}

static LRESULT CALLBACK hiddenWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_TRAY) {
        if (lp == WM_RBUTTONUP) {
            if (g.tray) g.tray->showContextMenu(hwnd);
        } else if (lp == WM_LBUTTONDBLCLK) {
            if (g.overlay) g.overlay->toggle();
        }
        return 0;
    }
    if (msg == WM_COMMAND) {
        UINT id = LOWORD(wp);
        if (id == SystemTray::ID_SHOW) {
            if (g.overlay) g.overlay->show();
        } else if (id == SystemTray::ID_HIDE) {
            if (g.overlay) g.overlay->hide();
        } else if (id == SystemTray::ID_START) {
            startMonitoring();
        } else if (id == SystemTray::ID_STOP) {
            stopMonitoring();
        } else if (id == SystemTray::ID_SETTINGS) {
            if (g.settings) g.settings->show(g.hInst, hwnd);
        } else if (id == SystemTray::ID_ADJUST) {
            if (g.overlay) {
                bool on = !g.overlay->adjustMode();
                g.overlay->setAdjustMode(on);
                if (g.tray) g.tray->updateTooltip(on ? L"NetSpeed: modo ajuste (arraste)" : L"NetSpeed Monitor");
            }
        } else if (id == SystemTray::ID_EXIT) {
            exitApp();
        }
        return 0;
    }
    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, LPWSTR, int) {
    g.hInst = hInst;

    // hidden window
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = hiddenWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = L"NetSpeedHidden";
    RegisterClassExW(&wc);
    g.hiddenWnd = CreateWindowExW(0, L"NetSpeedHidden", L"NetSpeedHidden", 0,
        0,0,0,0, HWND_MESSAGE, nullptr, hInst, nullptr);

    g.overlay = new OverlayWindow();
    if (!g.overlay->create(hInst)) {
        MessageBoxW(nullptr, L"Failed to create overlay", L"NetSpeed Monitor", MB_OK);
    }

    g.monitor = new NetworkMonitor();
    g.monitor->setCallback([](const SpeedSample& s) {
        if (g.overlay && g.overlay->visible()) {
            g.overlay->setSpeeds(s.downloadBps, s.uploadBps);
        }
        if (g.tray) {
            wchar_t buf[128];
            std::wstring dn = OverlayWindow::formatSpeed(s.downloadBps);
            std::wstring up = OverlayWindow::formatSpeed(s.uploadBps);
            swprintf(buf, 128, L"NetSpeed: %s down / %s up", dn.c_str(), up.c_str());
            g.tray->updateTooltip(buf);
        }
    });

    g.tray = new SystemTray();
    g.tray->create(hInst, g.hiddenWnd, WM_TRAY);
    g.tray->setCommandHandler([](UINT){});

    g.settings = new Settings(*g.monitor, *g.overlay);
    g.settings->load();
    g.overlay->setSettings(g.settings);
    int px, py; bool has;
    g.settings->loadPosition(px, py, has);
    g.overlay->applySavedPosition(px, py, has);

    startMonitoring();

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    // cleanup
    stopMonitoring();
    if (g.settings) { delete g.settings; g.settings = nullptr; }
    if (g.monitor) { delete g.monitor; g.monitor = nullptr; }
    if (g.tray) { g.tray->remove(); delete g.tray; g.tray = nullptr; }
    if (g.overlay) { delete g.overlay; g.overlay = nullptr; }
    return (int)msg.wParam;
}
