#pragma once
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#include <windows.h>
#undef NTSTATUS
typedef LONG NTSTATUS;
#include <netioapi.h>
#include <iphlpapi.h>
#include <string>
#include <vector>

struct NetInterfaceInfo {
    DWORD index = 0;
    std::wstring name;
    std::wstring description;
    std::wstring type;
    bool up = false;
};

class NetworkInterface {
public:
    static std::vector<NetInterfaceInfo> enumerate();
    // Returns index of the interface used for default route (0 on failure).
    static DWORD getActiveIndex();
    // Reads cumulative byte counters for given interface index.
    static bool getStats(DWORD index, unsigned long long& inBytes, unsigned long long& outBytes);
    static std::wstring typeFor(DWORD ifType);
};
