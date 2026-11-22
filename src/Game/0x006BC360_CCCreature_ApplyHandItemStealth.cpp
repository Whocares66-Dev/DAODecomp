// Candidate for 0x006BC360 CCCreature::ApplyHandItemStealth.

#include <new>
// Supplement the static helper defined in 0x0079F410 without changing layout.
#define SetCreator(id) SetCreator(id); static void __cdecl SetCreatorFromObjectId(CGameEffect* effect, int creatorId)
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#undef SetCreator

namespace SmartData {
class Attribute {
public:
    int Get();
    int unk0;
};
}

class CCItem;
// The context argument keeps allocation cleanup in its own stack slot.
__forceinline void* operator new(unsigned n, CCItem* item) { return ::operator new(n); }
__forceinline void operator delete(void* p, CCItem* item) { ::operator delete(p); }

class CCItem {
public:
    void RemovePropertyVfx(CCItem* item);
    char pad0[4];
    SmartData::Attribute attr4;   // 0x04
    char pad1[0x70 - 8];
    char effects[sizeof(SEffectsHolder)]; // 0x70 abstract base subobject storage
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
        static_cast<volatile int&>(effect->durationType) = 4;
        effect->SetInteger(0, s_stealthCrustVfxId);
        *(int*)((char*)effect + 0x44) = 0x186eb; // abilityId
        int creatorId = it->attr4.Get();
        CGameEffect::SetCreatorFromObjectId(effect, creatorId);
        reinterpret_cast<SEffectsHolder*>(it->effects)->AddEffect(effect);
    }
}
