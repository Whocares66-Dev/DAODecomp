class CCCreature;

struct SyncRecord {
    int pad0[3];
    float rate;
};

class SyncAlign {
public:
    bool IsRateNegative();

    int partnerId;
    int followerId;
    CCCreature* owner;
    SyncRecord* record;
};

// FUNCTION: 0x0069F840
bool SyncAlign::IsRateNegative()
{
    if (record != 0) {
        return record->rate < -9.999999974752427e-07f ? 1 : 0;
    }
    return false;
}
