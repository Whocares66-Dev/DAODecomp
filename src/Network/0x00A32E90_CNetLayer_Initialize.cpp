// Candidate for 0x00A32E90 CNetLayer::Initialize. Check: python tools/daocheck.py <this file>

struct CNetLayerSessionListEntry;

class CNetLayerInternal {
public:
    char pad[0xd14];
    CNetLayerInternal(void* owner);
};

class CNetLayerBufferPool {
public:
    char pad[0x438];
    CNetLayerBufferPool();
};

class CNetLayerWindow {
public:
    char pad[0x950];
    void Reset(void* netLayer);
};

class CNetLayerPlayerInfo {
public:
    char pad[0x100];
    void Clear();
};

class CNetLayer {
public:
    int pad0;
    void* owner;
    CNetLayerInternal* internal;
    int initialized;
    CNetLayerWindow windows[4];
    CNetLayerPlayerInfo players[4];
    CNetLayerBufferPool* bufferPool;
    char pad2954[0x43114 - 0x2954];
    int sessionOpen;
    char pad43118[0x4316c - 0x43118];
    unsigned int maxPlayers;
    int sessionListingActive;
    int sessionListingMode;
    int unk43178;
    unsigned int lastKeepAliveTick;
    unsigned int lastListingPollTick;
    unsigned int lastEndpointPurgeTick;
    CNetLayerSessionListEntry* sessionEntries;
    unsigned int pageMarkLimit[4];
    unsigned int sessionEntryCount;
    char pad431a0[0x431b4 - 0x431a0];
    int hostConnected;
    int joinInProgress;
    char pad431bc[0x431d8 - 0x431bc];
    int unk431d8;
    int joinResultReady;
    int joinResult;
    int joinStatus;
    int unk431e8;
    int unk431ec;
    unsigned int joinDeadlineTick;
    int resolvingHost;
    int resolveFinished;
    int resolveResult;
    unsigned int resolveDeadlineTick;
    int hostWindowIndex;
    int windowState1;
    int windowState2;
    char pad43210[0x43220 - 0x43210];
    int startMenuReturnArgument;
    unsigned short favoriteHostCount;
    unsigned short pad43226;
    void* favoriteHosts;
    unsigned short historyHostCount;
    unsigned short pad4322e;
    void* historyHosts;
    unsigned short buddyHostCount;
    unsigned short pad43236;
    void* buddyHosts;
    unsigned int highestWindowIndex;
    unsigned short unk43240;
    unsigned short pad43242;
    int unk43244;
    int anyWindowHasQueuedOutgoing;

    int Initialize(void* owner);
};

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
