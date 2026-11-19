// Candidate for 0x00A35100 CNetLayer::StartSessionListing

class CNetLayerInternal {
public:
    int pad0[0xcbc / 4];
    int field_cbc;
    int pad1[(0xcc8 - 0xcc0) / 4];
    unsigned short field_cc8;
};

class CNetLayerSessionListEntry {
public:
    CNetLayerSessionListEntry();
    ~CNetLayerSessionListEntry();
    int pad[0x8c / 4];
};

void* operator_new(unsigned int size);
void operator_delete(void* p);

class CNetLayer {
public:
    int StartSessionListing(int pageSize, int kind, void* hostAddress, unsigned short hostPort, int value, unsigned short countA, void* listA, unsigned short countB, void* listB, unsigned short countC, void* listC);
    int PurgeStaleEndpoints();
private:
    int pad0[2];
    CNetLayerInternal* internal;                 // 0x08
    int pad1[(0x43170 - 0xc) / 4];
    int sessionListingActive;                    // 0x43170
    int sessionListingMode;                      // 0x43174
    int listingValue;                            // 0x43178
    unsigned int lastKeepAliveTick;              // 0x4317c
    unsigned int lastListingPollTick;            // 0x43180
    int pad43184;                                // 0x43184
    CNetLayerSessionListEntry* sessionEntries;   // 0x43188
    unsigned int pageMarkLimit[4];               // 0x4318c
    unsigned int sessionEntryCount;              // 0x4319c
    unsigned int sessionPageSize;                // 0x431a0
    int sessionPageFlags[4];                     // 0x431a4
    int pad431b4[(0x43224 - 0x431b4) / 4];
    unsigned short favoriteHostCount;            // 0x43224
    unsigned short pad43226;
    void* favoriteHosts;                         // 0x43228
    unsigned short historyHostCount;             // 0x4322c
    unsigned short pad4322e;
    void* historyHosts;                          // 0x43230
    unsigned short buddyHostCount;               // 0x43234
    unsigned short pad43236;
    void* buddyHosts;                            // 0x43238
};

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
