// Candidate for 0x006B9170 CCCreature::SEffectsHolder_OnSyncEffectApplied.
namespace std { class wstring; }
// Supplement method declarations absent from the sparse shared layouts.
// These add no data or virtual slots.
#define unk7B0 unk7B0; bool GetSyncTreeName(std::wstring&); void ApplyAnimationTree(int, const std::wstring&, bool); void SetControllerInteractionCount(unsigned char)
#include "SyncAlign.h"
#undef unk7B0
#define SetInteger(a,b) SetInteger(a,b); int GetInteger(unsigned int); void SetFlag(unsigned int, int)
#define SetCreator(a) SetCreator(a); bool IsHolderCreator(CGameEffect*); int GetAnimationId(); int SyncPartner(CGameEffect*)
#include "SEffectsHolder.h"
#undef SetCreator
#undef SetInteger

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring(const char* text);
    ~wstring();
};
}

class AnimBase {
public:
    char pad0[0xe8];
    unsigned char easePositionFlag, easeYawFlag, unkEA;
};
struct ObjectId { unsigned int value; };
class CClientExoApp {
public:
    CCCreature* GetCreatureById(ObjectId id);
};
extern CClientExoApp* g_clientExoApp;
class CSSubActionHandler {
public:
    static void PlayEffectOneShotPlaced(CCCreature* creature, int placement, CGameEffect* effect);
};

// The callback receives the SEffectsHolder subobject at owner + 0x70.
// FUNCTION: 0x006B9170
void SEffectsHolder::SEffectsHolder_OnSyncEffectApplied(CGameEffect* effect)
{
    SEffectsHolder* holder = this;
    CDataArrays* arrays = &effect->arrays;
    ObjectId id = { *reinterpret_cast<unsigned int*>((char*)effect + 0x40) };
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    std::wstring name("");
    if (creature)
    {
        int creatorId = creature->attr.Get();
        int holderId = reinterpret_cast<CCCreature*>((char*)holder - 0x70)->attr.Get();
        if (creatorId != holderId && creature->GetSyncTreeName(name))
        {
            reinterpret_cast<CCCreature*>((char*)holder - 0x70)->ApplyAnimationTree(1, name, false);
            arrays->SetFlag(1, 1);
        }
    }
    AnimBase* anim = reinterpret_cast<AnimBase*>(holder->GetAnimation());
    if (anim != 0)
    {
        anim->easePositionFlag = 0;
        anim->easeYawFlag = 0;
        anim->unkEA = 0;
    }
    if (arrays->GetInteger(3) == 0)
    {
        CSSubActionHandler::PlayEffectOneShotPlaced(reinterpret_cast<CCCreature*>((char*)holder - 0x70), 0, effect);
    }
    else
    {
        int isHolder = reinterpret_cast<CGameEffect*>(this)->IsHolderCreator(effect);
        if (isHolder != 0)
        {
            SyncRecord* r = reinterpret_cast<SyncAlign*>((char*)holder + 0x6d4)->record;
            SyncAlign* sync = reinterpret_cast<SyncAlign*>((char*)holder + 0x6d4);
            if (r != 0)
            {
                r->dwarfOffset = 1.0f;
            }
            unsigned int partner = reinterpret_cast<CGameEffect*>(this)->SyncPartner(effect);
            int row = *reinterpret_cast<int*>((char*)effect + 0x44);
            sync->SetDwarfOffsetFromTable(0x65, row, partner);
        }
        int animId = effect->GetAnimationId();
        CCCreature* owner = reinterpret_cast<CCCreature*>((char*)holder - 0x70);
        typedef void (__thiscall *PlayFn)(CCCreature*, int, float, float, unsigned char);
        reinterpret_cast<PlayFn>((*reinterpret_cast<void***>(owner))[44])(owner, animId, 1.0f, -2.0f, 1);
    }
    arrays->SetFlag(0, 1);
    int v = arrays->GetInteger(0);
    if (v == 1)
    {
        arrays->SetFlag(2, v);
        reinterpret_cast<CCCreature*>((char*)holder - 0x70)->SetControllerInteractionCount(0);
        *((unsigned char*)holder + 0x3b0) = 1;
    }
}
