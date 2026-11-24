// Candidate for 0x00751FB0 CCPlaceable::OnModelReady.
#include "C2DASource.h"
#include "SEffectsHolder.h"
#include "CCPlaceable.h"

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};
struct GameRules {
    int unk0;
    GdaStore* gdaStore;
};
extern GameRules* g_rules;

class AnimBase {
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
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void AddTree(ECBase::ECString* name, int count);
    bool SetPosition(void* position);
    bool SetOrientation(void* orientation);
};

// FUNCTION: 0x00751FB0
void CCPlaceable::OnModelReady(int failed)
{
    if (failed == 0)
    {
        SEffectsHolder* effects = reinterpret_cast<SEffectsHolder*>(reinterpret_cast<char*>(this) + 0x70);  // the SEffectsHolder base, taken without the null test
        AnimBase* anim = reinterpret_cast<AnimBase*>(effects->GetAnimation());
        anim->SetPosition(&position);
        anim->SetOrientation(&orientation + 1);  // placementRotation, the Quaternion at +0x140 (CCObject.h keeps the bytes as padding)
        ECBase::ECString name;
        C2DASource* table = g_rules->gdaStore->FindTable(0x5d);
        unsigned short row = appearance;
        table->GetStringByRowId(row, 0x70f463fa, &name);
        anim->AddTree(&name, 5);
        ForScript_SetPlaceableState(state, 1);
        CollectNodePoints();
        // This caller consumes SEffectsHolder::IsActive (slot 27) as a byte-sized bool.
        typedef bool (__thiscall *IsActiveFn)(SEffectsHolder*);
        SetActive((*reinterpret_cast<IsActiveFn**>(effects))[27](effects));
        height = GetModelTopHeight();
        loadFinished = 1;
    }
}
