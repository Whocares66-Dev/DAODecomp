// Candidate for 0x00A35100 CNetLayer::StartSessionListing

#include "CNetLayerInternal.h"  // verified class header (tools/adopt.py)

// These headers carry independent, equally sized ABI string declarations.
#define wstring SessionInfoWString
#include "CNetLayerSessionInfo.h"  // verified class header (tools/adopt.py)
#undef wstring

// Isolate the entry header's auxiliary declarations from the shared types.
#define wstring SessionListWString
#define CNetLayerSessionInfo SessionListEntrySessionInfo
#include "CNetLayerSessionListEntry.h"  // verified class header (tools/adopt.py)
#undef CNetLayerSessionInfo
#undef wstring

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
