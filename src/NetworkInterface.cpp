#include "NetworkInterface.h"
#include <algorithm>

std::vector<NetInterfaceInfo> NetworkInterface::enumerate() {
    std::vector<NetInterfaceInfo> result;
    MIB_IF_TABLE2* table = nullptr;
    if (GetIfTable2(&table) != NO_ERROR || !table) return result;
    for (ULONG i = 0; i < table->NumEntries; i++) {
        MIB_IF_ROW2& row = table->Table[i];
        if (row.Type == IF_TYPE_SOFTWARE_LOOPBACK) continue;
        NetInterfaceInfo info;
        info.index = row.InterfaceIndex;
        info.name = row.Alias;
        if (info.name.empty()) info.name = row.Description;
        info.description = row.Description;
        info.type = typeFor(row.Type);
        info.up = (row.OperStatus == IfOperStatusUp);
        result.push_back(info);
    }
    FreeMibTable(table);
    return result;
}

DWORD NetworkInterface::getActiveIndex() {
    DWORD idx = 0;
    // default destination 0.0.0.0
    if (GetBestInterface(0, &idx) == NO_ERROR && idx != 0) return idx;
    // fallback: interface with max (in+out) among up
    MIB_IF_TABLE2* table = nullptr;
    if (GetIfTable2(&table) != NO_ERROR || !table) return 0;
    unsigned long long best = 0;
    DWORD bestIdx = 0;
    for (ULONG i = 0; i < table->NumEntries; i++) {
        MIB_IF_ROW2& row = table->Table[i];
        if (row.Type == IF_TYPE_SOFTWARE_LOOPBACK) continue;
        if (row.OperStatus != IfOperStatusUp) continue;
        unsigned long long total = row.InOctets + row.OutOctets;
        if (total > best) { best = total; bestIdx = row.InterfaceIndex; }
    }
    FreeMibTable(table);
    return bestIdx;
}

bool NetworkInterface::getStats(DWORD index, unsigned long long& inBytes, unsigned long long& outBytes) {
    MIB_IF_ROW2 row;
    ZeroMemory(&row, sizeof(row));
    row.InterfaceIndex = index;
    if (GetIfEntry2(&row) != NO_ERROR) return false;
    inBytes = row.InOctets;
    outBytes = row.OutOctets;
    return true;
}

std::wstring NetworkInterface::typeFor(DWORD ifType) {
    switch (ifType) {
        case IF_TYPE_ETHERNET_CSMACD: return L"Ethernet";
        case IF_TYPE_IEEE80211: return L"Wi-Fi";
        case IF_TYPE_PPP: return L"PPP";
        case IF_TYPE_TUNNEL: return L"Tunnel";
        case IF_TYPE_SOFTWARE_LOOPBACK: return L"Loopback";
        default: return L"Other";
    }
}
