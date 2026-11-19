#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

// Virtual slots of the member table's vftable (slot 4 = RemoveMember, slot 6 = GetMemberId).
typedef unsigned int (__thiscall *GetMemberIdFn)(void* self, std::wstring* name);
typedef void (__thiscall *RemoveMemberFn)(void* self, unsigned int key);

class MemberTable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void RemoveMember(unsigned int key);
    virtual void Slot5();
    virtual unsigned int GetMemberId(std::wstring* name);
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

// FUNCTION: 0x00719B70
void CCCreatureStats::UnregisterAttributes() {
    if (creatureAbilities != 0) {
        {
            std::wstring name(L"QuickSlots");
            void** vt = *(void***)&memberTable;
            unsigned int key = ((GetMemberIdFn)vt[6])(&memberTable, &name);
            ((RemoveMemberFn)vt[4])(&memberTable, key);
        }
        {
            std::wstring name(L"QuickbarExpandValue");
            void** vt = *(void***)&memberTable;
            unsigned int key = ((GetMemberIdFn)vt[6])(&memberTable, &name);
            ((RemoveMemberFn)vt[4])(&memberTable, key);
        }
        {
            std::wstring name(L"QuickbarLocked");
            void** vt = *(void***)&memberTable;
            unsigned int key = ((GetMemberIdFn)vt[6])(&memberTable, &name);
            ((RemoveMemberFn)vt[4])(&memberTable, key);
        }
        {
            std::wstring name(L"AutoLevelUp");
            void** vt = *(void***)&memberTable;
            unsigned int key = ((GetMemberIdFn)vt[6])(&memberTable, &name);
            ((RemoveMemberFn)vt[4])(&memberTable, key);
        }
        {
            std::wstring name(L"PromptAutoLevelUp");
            void** vt = *(void***)&memberTable;
            unsigned int key = ((GetMemberIdFn)vt[6])(&memberTable, &name);
            ((RemoveMemberFn)vt[4])(&memberTable, key);
        }
        {
            std::wstring name(L"Spells");
            void** vt = *(void***)&memberTable;
            unsigned int key = ((GetMemberIdFn)vt[6])(&memberTable, &name);
            ((RemoveMemberFn)vt[4])(&memberTable, key);
        }
        {
            std::wstring name(L"Talents");
            void** vt = *(void***)&memberTable;
            unsigned int key = ((GetMemberIdFn)vt[6])(&memberTable, &name);
            ((RemoveMemberFn)vt[4])(&memberTable, key);
        }
        {
            std::wstring name(L"Skills");
            void** vt = *(void***)&memberTable;
            unsigned int key = ((GetMemberIdFn)vt[6])(&memberTable, &name);
            ((RemoveMemberFn)vt[4])(&memberTable, key);
        }
        {
            std::wstring name(L"ItemAbilities");
            void** vt = *(void***)&memberTable;
            unsigned int key = ((GetMemberIdFn)vt[6])(&memberTable, &name);
            ((RemoveMemberFn)vt[4])(&memberTable, key);
        }
        {
            std::wstring name(L"TalentChains");
            void** vt = *(void***)&memberTable;
            unsigned int key = ((GetMemberIdFn)vt[6])(&memberTable, &name);
            ((RemoveMemberFn)vt[4])(&memberTable, key);
        }
        {
            std::wstring name(L"SpellChains");
            void** vt = *(void***)&memberTable;
            unsigned int key = ((GetMemberIdFn)vt[6])(&memberTable, &name);
            ((RemoveMemberFn)vt[4])(&memberTable, key);
        }
        {
            std::wstring name(L"SkillChains");
            void** vt = *(void***)&memberTable;
            unsigned int key = ((GetMemberIdFn)vt[6])(&memberTable, &name);
            ((RemoveMemberFn)vt[4])(&memberTable, key);
        }
        CreatureAbilities* a = creatureAbilities;
        if (a != 0) {
            a->~CreatureAbilities();
            ECMemory_Free(a);
        }
        creatureAbilities = 0;
        properties.DeleteHeroicStatList();
    }
}
