#include "VC8StringOperations.h"
#include "../../include/CNetLayerSessionListEntry.h"

extern int DAT_00B58DF4;

class ECMemory {
public:
    static void operator_delete(void* p);
};

// From src/Network/0x00A32BE0_CNetLayerSessionListEntry_CNetLayerSessionListEntry.cpp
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

// From src/Network/0x00A34C40_CNetLayerSessionListEntry_CNetLayerSessionListEntry.cpp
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
