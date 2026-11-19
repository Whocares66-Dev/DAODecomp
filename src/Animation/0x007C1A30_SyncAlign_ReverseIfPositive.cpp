// Candidate for 0x007C1A30 SyncAlign::ReverseIfPositive.

class SyncAlign;

struct SyncRecord {
    int pad0[3];
    float unk0C;
};

class SyncAlign {
public:
    void SetRate(float rate);
    void ReverseIfPositive();

    int partnerId;
    int followerId;
    void* owner;
    SyncRecord* record;
};

// FUNCTION: 0x007C1A30
void SyncAlign::ReverseIfPositive()
{
    static float s_reverseRate = -10.0f;
    SyncRecord* rec = record;
    if (rec != 0 && rec->unk0C > 9.999999974752427e-07f) {
        SetRate(s_reverseRate);
    }
}
