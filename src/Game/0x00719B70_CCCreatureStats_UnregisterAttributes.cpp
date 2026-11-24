#include "ECBase/ECString.h"
#include <windows.h>


// Virtual slots of the member table's vftable (slot 4 = RemoveMember, slot 6 = GetMemberId).
typedef unsigned int (__thiscall *GetMemberIdFn)(void* self, ECBase::ECString* name);
typedef void (__thiscall *RemoveMemberFn)(void* self, unsigned int key);

class MemberTable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void RemoveMember(unsigned int key);
    virtual void Slot5();
    virtual unsigned int GetMemberId(ECBase::ECString* name);
};

class CreatureAbilities {
public:
    ~CreatureAbilities();
};

class CreatureProperties {
public:
    int pad[9];
    void DeleteHeroicStatList();
};

void __cdecl ECMemory_Free(void* p);

class CCCreatureStats {
public:
    int pad0[7];
    MemberTable memberTable;
    int pad1[(0x190 - 0x20) / 4];
    CreatureProperties properties;
    CreatureAbilities* creatureAbilities;
    void UnregisterAttributes();
};

// Each member name is the caller's temporary (no /GS buffer cookie).
static __forceinline void UnregisterNamedMember(void* table, const ECBase::ECString& name)
{
    void** vt = *(void***)table;
    unsigned int key = ((GetMemberIdFn)vt[6])(table, (ECBase::ECString*)&name);
    ((RemoveMemberFn)vt[4])(table, key);
}

// FUNCTION: 0x00719B70
void CCCreatureStats::UnregisterAttributes() {
    if (creatureAbilities != 0) {
        UnregisterNamedMember(&memberTable, L"QuickSlots");
        UnregisterNamedMember(&memberTable, L"QuickbarExpandValue");
        UnregisterNamedMember(&memberTable, L"QuickbarLocked");
        UnregisterNamedMember(&memberTable, L"AutoLevelUp");
        UnregisterNamedMember(&memberTable, L"PromptAutoLevelUp");
        UnregisterNamedMember(&memberTable, L"Spells");
        UnregisterNamedMember(&memberTable, L"Talents");
        UnregisterNamedMember(&memberTable, L"Skills");
        UnregisterNamedMember(&memberTable, L"ItemAbilities");
        UnregisterNamedMember(&memberTable, L"TalentChains");
        UnregisterNamedMember(&memberTable, L"SpellChains");
        UnregisterNamedMember(&memberTable, L"SkillChains");
        CreatureAbilities* a = creatureAbilities;
        if (a != 0) {
            a->~CreatureAbilities();
            ECMemory_Free(a);
        }
        creatureAbilities = 0;
        properties.DeleteHeroicStatList();
    }
}
