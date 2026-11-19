// Candidate for 0x007C15C0 SyncAlign::SetDwarfOffset.
#include <math.h>

class CCCreature;

struct SyncRecord {
    int pad0[5];
    float dwarfOffset;
};

class SyncAlign {
public:
    SyncRecord* GetRecord();
    void SetDwarfOffset(float value);

    static float s_dwarfOffset;

    int partnerId;
    int followerId;
    CCCreature* owner;
    void* record;
};

// FUNCTION: 0x007C15C0
void SyncAlign::SetDwarfOffset(float value)
{
    SyncRecord* rec = GetRecord();
    float d = s_dwarfOffset - 1.0;
    d = fabs(d);
    if (d < 9.999999974752427e-07f) {
        rec->dwarfOffset = value;
    } else {
        rec->dwarfOffset = s_dwarfOffset;
    }
}
