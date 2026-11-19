// Candidate for 0x00A34C40 CNetLayerSessionListEntry::~CNetLayerSessionListEntry.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class CNetLayerSessionInfo {
public:
    ~CNetLayerSessionInfo();
};

class ECMemory {
public:
    static void operator_delete(void* p);
};

class CNetLayerSessionListEntry {
public:
    int endpointId;
    unsigned int portEndpointId;
    std::wstring name8;
    char pad1[0x5c - 0x24];
    CNetLayerSessionInfo* sessionInfo;
    int mark;
    char pad2[0x70 - 0x64];
    std::wstring name70;
    ~CNetLayerSessionListEntry();
};

// FUNCTION: 0x00A34C40
CNetLayerSessionListEntry::~CNetLayerSessionListEntry()
{
    CNetLayerSessionInfo* info = sessionInfo;
    if (info != 0) {
        info->~CNetLayerSessionInfo();
        ECMemory::operator_delete(info);
        sessionInfo = 0;
    }
}
