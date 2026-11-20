// Candidate for 0x006BC360 CCCreature::ApplyHandItemStealth.

#include <new>

namespace SmartData {
class Attribute {
public:
    int Get();
    int unk0;
};
}

class CDataArrays {
public:
    void SetInteger(int key, int value);
};

class CCItem;

class CGameEffect : public CDataArrays {
public:
    CGameEffect(int durationType);
    // The context argument keeps the allocation cleanup in its own stack slot.
    __forceinline void* operator new(unsigned n, CCItem* item) { return ::operator new(n); }
    __forceinline void operator delete(void* p, CCItem* item) { ::operator delete(p); }
    char pad0[0x28];
    volatile int durationType;      // 0x28
    char pad1[0x44 - 0x2C];
    int abilityId;         // 0x44
    char pad2[0x7c - 0x48];
    static void SetCreatorFromObjectId(CGameEffect* effect, int creatorId);
};

class SEffectsHolder {
public:
    int AddEffect(CGameEffect* effect);
};

class CCItem {
public:
    void RemovePropertyVfx(CCItem* item);
    char pad0[4];
    SmartData::Attribute attr4;   // 0x04
    char pad1[0x70 - 8];
    SEffectsHolder effects;       // 0x70
};

class CCCreature {
public:
    static void RemoveItemStealthEffect(CCItem* item);
    static void ApplyHandItemStealth(CCItem* item);
};

// FUNCTION: 0x006BC360
void CCCreature::ApplyHandItemStealth(CCItem* item)
{

    static volatile int s_stealthCrustVfxId = 0;
    CCItem* it = item;
    RemoveItemStealthEffect(item);
    it->RemovePropertyVfx(item);
    CGameEffect* effect = new (item) CGameEffect(4);

    if (effect != 0)
    {
        effect->durationType = 4;
        effect->SetInteger(0, s_stealthCrustVfxId);
        effect->abilityId = 0x186eb;
        int creatorId = it->attr4.Get();
        CGameEffect::SetCreatorFromObjectId(effect, creatorId);
        it->effects.AddEffect(effect);
    }
}
