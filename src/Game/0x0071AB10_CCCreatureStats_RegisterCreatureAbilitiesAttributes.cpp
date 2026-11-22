namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int unk0;
    union { wchar_t* ptr; int buf[4]; } storage;
    unsigned int size;
    unsigned int capacity;
    __forceinline wchar_t* data() { return capacity >= 8 ? storage.ptr : (wchar_t*)storage.buf; }
};
}

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MemberTable {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void AddMember(unsigned int key, void* value);
    virtual void vf4();
    virtual void SetMemberName(std::wstring* name, unsigned int key);
};
}

class CreatureAbilities {
public:
    char pad0[0x10];
    int quickSlots[4];      // 0x10
    char pad1[0x10];
    int autoLevelUp[4];     // 0x30
    int spells[7];          // 0x40
    int talents[7];         // 0x5c
    int skills[7];          // 0x78
    int itemAbilities[7];   // 0x94
    int talentChains[7];    // 0xb0
    int spellChains[7];     // 0xcc
    int skillChains[7];     // 0xe8
};

class CCCreatureStats {
public:
    char pad0[0x1c];
    Messages::MemberTable memberTable;   // 0x1c
    char pad1[0x1b4 - 0x20];
    CreatureAbilities* creatureAbilities;  // 0x1b4
    void RegisterCreatureAbilitiesAttributes();
};

// FUNCTION: 0x0071AB10
void CCCreatureStats::RegisterCreatureAbilitiesAttributes()
{
    if (creatureAbilities != 0) {
        Messages::MemberTable* this_00;
        {
            std::wstring name(L"QuickSlots");
            this_00 = &memberTable;
            void* value = &creatureAbilities->quickSlots;
            unsigned int key = Crc32Wide(name.data(), name.size);
            this_00->AddMember(key, value);
            this_00->SetMemberName(&name, key);
        }
        {
            std::wstring name(L"QuickbarLocked");
            void* value = creatureAbilities;
            unsigned int key = Crc32Wide(name.data(), name.size);
            this_00->AddMember(key, value);
            this_00->SetMemberName(&name, key);
        }
        {
            std::wstring name(L"AutoLevelUp");
            void* value = &creatureAbilities->autoLevelUp;
            unsigned int key = Crc32Wide(name.data(), name.size);
            this_00->AddMember(key, value);
            this_00->SetMemberName(&name, key);
        }
        {
            std::wstring name(L"Spells");
            void* value = &creatureAbilities->spells;
            unsigned int key = Crc32Wide(name.data(), name.size);
            this_00->AddMember(key, value);
            this_00->SetMemberName(&name, key);
        }
        {
            std::wstring name(L"Talents");
            void* value = &creatureAbilities->talents;
            unsigned int key = Crc32Wide(name.data(), name.size);
            this_00->AddMember(key, value);
            this_00->SetMemberName(&name, key);
        }
        {
            std::wstring name(L"Skills");
            void* value = &creatureAbilities->skills;
            unsigned int key = Crc32Wide(name.data(), name.size);
            this_00->AddMember(key, value);
            this_00->SetMemberName(&name, key);
        }
        {
            std::wstring name(L"ItemAbilities");
            void* value = &creatureAbilities->itemAbilities;
            unsigned int key = Crc32Wide(name.data(), name.size);
            this_00->AddMember(key, value);
            this_00->SetMemberName(&name, key);
        }
        {
            std::wstring name(L"TalentChains");
            void* value = &creatureAbilities->talentChains;
            unsigned int key = Crc32Wide(name.data(), name.size);
            this_00->AddMember(key, value);
            this_00->SetMemberName(&name, key);
        }
        {
            std::wstring name(L"SpellChains");
            void* value = &creatureAbilities->spellChains;
            unsigned int key = Crc32Wide(name.data(), name.size);
            this_00->AddMember(key, value);
            this_00->SetMemberName(&name, key);
        }
        {
            std::wstring wStack_28(L"SkillChains");
            void* value = &creatureAbilities->skillChains;
            unsigned int key = Crc32Wide(wStack_28.data(), wStack_28.size);
            this_00->AddMember(key, value);
            this_00->SetMemberName(&wStack_28, key);
        }
    }
}
