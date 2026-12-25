#pragma once
#include <windows.h>
#include <string>
#include <functional>
#include <atomic>
#include "NetworkInterface.h"

struct SpeedSample {
    double downloadBps = 0; // bytes/sec
    double uploadBps = 0;
    DWORD interfaceIndex = 0;
    std::wstring interfaceName;
    std::wstring interfaceType;
};

class NetworkMonitor {
public:
    using Callback = std::function<void(const SpeedSample&)>;
    NetworkMonitor();
    ~NetworkMonitor();

    void setCallback(Callback cb);
    void setUpdateIntervalMs(int ms);
    void setManualInterface(DWORD index); // 0 = auto
    void start();
    void stop();
    bool running() const { return m_running.load(); }

    std::vector<struct NetInterfaceInfo> listInterfaces();

private:
    static DWORD WINAPI threadProc(LPVOID param);
    void run();

    Callback m_cb;
    int m_intervalMs = 1000;
    DWORD m_manualIndex = 0;
    std::atomic<bool> m_running{false};
    std::atomic<bool> m_stop{false};
    HANDLE m_thread = nullptr;
    unsigned long long m_prevIn = 0, m_prevOut = 0;
    DWORD m_prevIndex = 0;
    ULONGLONG m_prevTime = 0;
    bool m_hasPrev = false;
};
