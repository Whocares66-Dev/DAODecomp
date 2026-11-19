#include <string.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

class CNetLayerSessionInfo {
public:
    char pad[0x78];
    CNetLayerSessionInfo();
    ~CNetLayerSessionInfo();
};

extern int DAT_00B58DF4;

class CNetLayerSessionListEntry {
public:
    int endpointId;
    unsigned int portEndpointId;
    std::wstring name8;
    int unk24;
    int unk28;
    unsigned int pingSendTicks[4];
    unsigned int pingReplyTicks[4];
    unsigned int pingTotal;
    unsigned int pingCount;
    int pingStarted;
    unsigned int pingDeadlineTick;
    CNetLayerSessionInfo* sessionInfo;
    int mark;
    int unk64;
    int unk68;
    int unk6C;
    std::wstring name70;
    CNetLayerSessionListEntry();
    ~CNetLayerSessionListEntry();
};

// FUNCTION: 0x00A32BE0
CNetLayerSessionListEntry::CNetLayerSessionListEntry()
{
    endpointId = DAT_00B58DF4;
    portEndpointId = DAT_00B58DF4;
    unk24 = 0;
    memset(pingSendTicks, 0, sizeof(pingSendTicks));
    memset(pingReplyTicks, 0, sizeof(pingReplyTicks));
    pingTotal = 0;
    pingCount = 0;
    pingStarted = 0;
    pingDeadlineTick = 0xffffffff;
    sessionInfo = new CNetLayerSessionInfo();
    mark = 0;
    unk68 = 0;
    unk6C = 0;
}
