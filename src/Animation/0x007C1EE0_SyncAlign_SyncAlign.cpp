// Candidate for 0x007C1EE0 SyncAlign::~SyncAlign.

class CCCreature;
namespace ECMemory {
    void Free(void* p);
}

class SyncAlign {
public:
    ~SyncAlign();
    void StopPartnerRate();

    int partnerId;
    int followerId;
    CCCreature* owner;
    void* record;
};

// FUNCTION: 0x007C1EE0
SyncAlign::~SyncAlign()
{
    StopPartnerRate();
    if (record != 0) {
        ECMemory::Free(record);
        record = 0;
    }
}
