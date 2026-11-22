// Candidate for 0x00A32E90 CNetLayer::Initialize. Check: python tools/daocheck.py <this file>

#include <winsock2.h>
#include "CNetLayerBufferPool.h"  // verified class header (tools/adopt.py)
// CNetLayerInternal carries an independent legacy buffer-pool declaration.
// Keep it distinct from the verified pool used for allocation below.
#define CNetLayerBufferPool InternalBufferPool
#include "CNetLayerInternal.h"  // verified class header (tools/adopt.py)
#undef CNetLayerBufferPool
// These headers carry independent ABI string declarations of the same size.
#define wstring PlayerInfoWString
#include "CNetLayerPlayerInfo.h"  // verified class header (tools/adopt.py)
#undef wstring
struct CNetLayerSessionListEntry;

class CNetLayerWindow {
public:
    char pad[0x950];
    void Reset(void* netLayer);
};

#define DAOH_NOUNION
#define DAOH_HAS_CNetLayerPlayerInfo
#define DAOH_HAS_CNetLayerWindow
#include <CNetLayer.h>

// FUNCTION: 0x00A32E90
int CNetLayer::Initialize(void* owner)
{
    if (initialized == 1)
        return 0;
    hostConnected = 0;
    windowState1 = 0;
    windowState2 = 0;
    this->owner = owner;
    hostWindowIndex = -1;
    sessionOpen = 0;
    maxPlayers = 0;
    sessionListingActive = 0;
    lastEndpointPurgeTick = 0;
    internal = new CNetLayerInternal(owner);
    bufferPool = new CNetLayerBufferPool();
    CNetLayerPlayerInfo* p = players;
    CNetLayerWindow* w = windows;
    int count = 4;
    do {
        w->Reset(this);
        p->Clear();
        w = (CNetLayerWindow*)((char*)w + 0x950);
        ++p;
    } while (--count != 0);
    int result = 1;
    highestWindowIndex = 0;
    initialized = result;
    sessionListingActive = 0;
    sessionListingMode = 0;
    unk43178 = 0;
    lastKeepAliveTick = 0;
    lastListingPollTick = 0;
    lastEndpointPurgeTick = 0;
    sessionEntries = 0;
    pageMarkLimit[0] = 0;
    pageMarkLimit[1] = 0;
    pageMarkLimit[2] = 0;
    pageMarkLimit[3] = 0;
    sessionEntryCount = 0;
    joinInProgress = 0;
    unk431d8 = 0;
    joinResultReady = 0;
    joinResult = 0;
    joinStatus = 0;
    unk431e8 = 0;
    unk431ec = 0;
    joinDeadlineTick = 0;
    resolvingHost = 0;
    resolveFinished = 0;
    resolveResult = 0;
    resolveDeadlineTick = 0;
    windowState1 = 0;
    windowState2 = 0;
    startMenuReturnArgument = 0;
    favoriteHostCount = 0;
    favoriteHosts = 0;
    historyHostCount = 0;
    historyHosts = 0;
    buddyHostCount = 0;
    buddyHosts = 0;
    unk43240 = 0;
    unk43244 = -1;
    anyWindowHasQueuedOutgoing = 0;
    return result;
}
