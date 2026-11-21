// Candidate for 0x007C1690 SyncAlign::SetRate. Check: python tools/daocheck.py <this file>
#include <math.h>

class CCCreature;

namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

class RootMotion {
public:
    void Rebase(Math::Vector4f* a, Math::Vector4f* b);

    char pad0[0x68];
    unsigned char unk68;
    unsigned char unk69;
    unsigned char unk6a;
};

class AnimNode {
public:
    RootMotion* GetRootMotion() { return &rootMotion; }

    char pad0[0x80];
    RootMotion rootMotion;
};

class CCAnimBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual AnimNode* GetAnimation();
};

class CCCreature {
public:
    __forceinline void Rebase(Math::Vector4f* a, Math::Vector4f* b) { animIface.GetAnimation()->GetRootMotion()->Rebase(a,b); }
    char pad0[0x70];
    CCAnimBase animIface;
    char pad1[0x120 - 0x74];
    Math::Vector4f unk120;
    Math::Vector4f unk130;
    char pad2[0x748 - 0x140];
    int unk748;
};

struct SyncRecord {
    CCCreature* partner;
    void* partnerNode;
    void* ownRootNode;
    float rate;
    unsigned char atGoal;
};

class SyncAlign {
public:
    SyncRecord* GetRecord();
    void SetRate(float rate);

    int partnerId;
    int followerId;
    CCCreature* owner;
    SyncRecord* record;
};

// FUNCTION: 0x007C1690
void SyncAlign::SetRate(float rate)
{
    static volatile float s_maxRate = 99.0f;
    float absRate = fabs(rate);
    if (absRate > 9.999999974752427e-07f) {
        SyncRecord* rec = GetRecord();
        if (rec->partner != 0 && rec->partnerNode != 0 && rec->ownRootNode != 0) {
            if (s_maxRate < rate) {
                rec->atGoal = 1;
                rec->rate = rate;
                return;
            }
            if (rate < 0.0f) {
                rec->atGoal = 0;
                owner->Rebase(&owner->unk120,&owner->unk130);
                rec->rate = rate;
                return;
            }
            rec->rate = rate;
            return;
        }
        rec->rate = 0.0f;
        return;
    }
    if (record != 0) {
        float absOld = fabs(record->rate);
        if (absOld > 0.0f) {
            if (record->partner != 0) {
                record->partner->unk748 = -1;
                record->partner = 0;
            }
            record->partnerNode = 0;
            record->ownRootNode = 0;
            record->atGoal = 0;
            record->rate = 0.0f;
            AnimNode* anim = owner->animIface.GetAnimation();
            RootMotion* rm = anim->GetRootMotion();
            rm->unk68 = 0;
            rm->unk69 = 0;
            rm->unk6a = 0;
        }
    }
}
