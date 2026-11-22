// Candidate for 0x00A35100 CNetLayer::StartSessionListing

#include "CNetLayerInternal.h"  // verified class header (tools/adopt.py)

// Use the shared std::wstring above; the session-entry header redeclares it.
class CNetLayerSessionInfo {
public:
    char pad[0x78];
    CNetLayerSessionInfo();
    ~CNetLayerSessionInfo();
};

class CNetLayerSessionListEntry {
public:
    CNetLayerSessionListEntry();
    ~CNetLayerSessionListEntry();
    int endpointId;  // +0x0 own, 4 files [type?]; also: int unk0 (used, 1 files), unsigned int endpointId (structs.csv, 1 files)
    unsigned int portEndpointId;  // +0x4 own, 3 files
    std::wstring name8;  // +0x8 own, 2 files
    int unk24;  // +0x24 own, 1 files
    int unk28;  // +0x28 own, 1 files
    unsigned int pingSendTicks[4];  // +0x2C own, 3 files
    unsigned int pingReplyTicks[4];  // +0x3C own, 3 files
    unsigned int pingTotal;  // +0x4C own, 1 files; also: int pingTotal (used, 1 files)
    unsigned int pingCount;  // +0x50 own, 2 files
    int pingStarted;  // +0x54 own, 3 files
    unsigned int pingDeadlineTick;  // +0x58 own, 3 files
    CNetLayerSessionInfo* sessionInfo;  // +0x5C own, 2 files
    int mark;  // +0x60 own, 3 files; also: int unk60 (used, 1 files)
    int unk64;  // +0x64 own, 1 files
    int unk68;  // +0x68 own, 1 files
    int unk6C;  // +0x6C own, 1 files
    std::wstring name70;  // +0x70 own, 2 files
};

void* operator_new(unsigned int size);
void operator_delete(void* p);

#include <CNetLayer.h>

// FUNCTION: 0x00A35100
int CNetLayer::StartSessionListing(int pageSize, int kind, void* hostAddress, unsigned short hostPort, int value, unsigned short countA, void* listA, unsigned short countB, void* listB, unsigned short countC, void* listC)
{
    if (sessionListingActive == 1)
        return 0;
    lastKeepAliveTick = 0;
    lastListingPollTick = 0;
    sessionListingActive = 1;
    sessionListingMode = kind;
    if (kind == 1) {
        if (hostAddress == 0)
            return 0;
        CNetLayerInternal* p = internal;
        p->field_cbc = *(int*)hostAddress;
        p->field_cc8 = hostPort;
    }
    listingValue = value;
    sessionPageSize = pageSize;
    sessionEntryCount = pageSize * 4;
    if (sessionEntries != 0) {
        delete[] sessionEntries;
    }
    sessionEntries = new CNetLayerSessionListEntry[sessionEntryCount];
    favoriteHostCount = countA;
    favoriteHosts = listA;
    historyHostCount = countB;
    historyHosts = listB;
    sessionPageFlags[0] = 0;
    sessionPageFlags[1] = 0;
    sessionPageFlags[2] = 0;
    sessionPageFlags[3] = 0;
    pageMarkLimit[0] = 1;
    pageMarkLimit[1] = 1;
    pageMarkLimit[2] = 1;
    pageMarkLimit[3] = 1;
    buddyHostCount = countC;
    buddyHosts = listC;
    PurgeStaleEndpoints();
    return 1;
}
