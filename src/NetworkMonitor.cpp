#include "NetworkMonitor.h"
#include <vector>

NetworkMonitor::NetworkMonitor() {}
NetworkMonitor::~NetworkMonitor() { stop(); }

void NetworkMonitor::setCallback(Callback cb) { m_cb = cb; }
void NetworkMonitor::setUpdateIntervalMs(int ms) { if (ms < 200) ms = 200; if (ms > 5000) ms = 5000; m_intervalMs = ms; }
void NetworkMonitor::setManualInterface(DWORD index) { m_manualIndex = index; m_hasPrev = false; }

std::vector<NetInterfaceInfo> NetworkMonitor::listInterfaces() { return NetworkInterface::enumerate(); }

void NetworkMonitor::start() {
    if (m_running.load()) return;
    m_stop.store(false);
    m_running.store(true);
    m_hasPrev = false;
    m_thread = CreateThread(nullptr, 0, threadProc, this, 0, nullptr);
}

void NetworkMonitor::stop() {
    m_stop.store(true);
    if (m_thread) {
        WaitForSingleObject(m_thread, 3000);
        CloseHandle(m_thread);
        m_thread = nullptr;
    }
    m_running.store(false);
}

DWORD WINAPI NetworkMonitor::threadProc(LPVOID param) {
    NetworkMonitor* self = (NetworkMonitor*)param;
    self->run();
    return 0;
}

void NetworkMonitor::run() {
    while (!m_stop.load()) {
        DWORD idx = m_manualIndex != 0 ? m_manualIndex : NetworkInterface::getActiveIndex();
        unsigned long long inB = 0, outB = 0;
        bool ok = NetworkInterface::getStats(idx, inB, outB);

        ULONGLONG now = GetTickCount64();
        SpeedSample sample;
        sample.interfaceIndex = idx;
        // find name/type
        auto ifs = NetworkInterface::enumerate();
        for (auto& ifc : ifs) {
            if (ifc.index == idx) {
                sample.interfaceName = ifc.name;
                sample.interfaceType = ifc.type;
                break;
            }
        }

        if (ok && m_hasPrev && idx == m_prevIndex) {
            ULONGLONG dt = now - m_prevTime;
            if (dt < 50) dt = 50;
            double secs = dt / 1000.0;
            // handle counter wrap / reset
            if (inB >= m_prevIn && outB >= m_prevOut) {
                sample.downloadBps = (inB - m_prevIn) / secs;
                sample.uploadBps = (outB - m_prevOut) / secs;
            } else {
                sample.downloadBps = 0;
                sample.uploadBps = 0;
            }
        } else {
            sample.downloadBps = 0;
            sample.uploadBps = 0;
        }

        m_prevIn = inB;
        m_prevOut = outB;
        m_prevIndex = idx;
        m_prevTime = now;
        m_hasPrev = true;

        if (m_cb) m_cb(sample);

        Sleep(m_intervalMs);
    }
}
