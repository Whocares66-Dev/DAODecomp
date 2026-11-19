// Candidate for 0x007C1550 SyncAlign::SyncAlign.

class CCCreature;
class SyncAlign {
public:
    SyncAlign(CCCreature* owner);

    int partnerId;
    int followerId;
    CCCreature* owner;
    void* record;
};

// FUNCTION: 0x007C1550
SyncAlign::SyncAlign(CCCreature* owner)
{
    partnerId = -1;
    followerId = -1;
    this->owner = owner;
    record = 0;
}
