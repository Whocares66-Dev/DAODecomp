#include "ECBase/ECDynArray.h"

struct Stub {
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    ECBase::ECDynArray<void*>* GetAddress_0xC();
};

class AbilityInstance {
public:
    void ResetAttributes();
    AbilityInstance* FindInList(int abilityId, void* instanceList, void* itemTag);
};

class Destroyer {
public:
    void AddAbilityInstance(AbilityInstance* instance);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0x260];
    Destroyer destroyer;
};

class CreatureAbilities {
public:
    void* GetInstanceList(unsigned int abilityType);
    bool HasQuickslotFor(int abilityId, void* itemTag);
    void RemoveQuickslotsFor(int abilityId, void* itemTag);
    void RemoveAbility(int abilityId, int type, void* tag);
};

class DeletingMap {
public:
    void DeleteAll();
};

class AbilityTreeNode {
public:
    void DestroyChildren();
};

extern DeletingMap g_guiAbilityRecords;

namespace AbilityChains {
    extern AbilityTreeNode s_skillRoot;
    extern AbilityTreeNode s_spellRoot;
    extern AbilityTreeNode s_talentRoot;
    extern unsigned char s_built;
    void Clear();
}

class CCParty {
public:
    int pad0[0x224 / 4];
    float followAccumulator;
    static float s_replanSeconds;
    void ForceReplan();
};

// From src/Game/0x0062CF60_CreatureAbilities_RemoveAbility.cpp
// FUNCTION: 0x0062CF60
void CreatureAbilities::RemoveAbility(int abilityId, int type, void* tag)
{
    Stub* list = (Stub*)GetInstanceList(type);
    void* origTag = tag;
    AbilityInstance* inst = ((AbilityInstance*)this)->FindInList(abilityId, list->GetAddress_0xC(), origTag);
    tag = inst;
    if (inst != 0) {
        if (type == 4) {
            if (HasQuickslotFor(abilityId, origTag)) {
                inst->ResetAttributes();
                return;
            }
        }
        RemoveQuickslotsFor(abilityId, origTag);
        list->GetAddress_0xC()->RemoveValue(tag);
        list->vfunc9();
        EclipseGame* game = EclipseGame::Get();
        game->destroyer.AddAbilityInstance(inst);
    }
}

// From src/Game/0x0062DA80_AbilityChains_Clear.cpp
// FUNCTION: 0x0062DA80
void AbilityChains::Clear()
{
    g_guiAbilityRecords.DeleteAll();
    s_skillRoot.DestroyChildren();
    s_spellRoot.DestroyChildren();
    s_talentRoot.DestroyChildren();
    s_built = 0;
}

// From src/Game/0x0062EB90_CCParty_ForceReplan.cpp
// FUNCTION: 0x0062EB90
void CCParty::ForceReplan()
{
    this->followAccumulator = s_replanSeconds;
}
