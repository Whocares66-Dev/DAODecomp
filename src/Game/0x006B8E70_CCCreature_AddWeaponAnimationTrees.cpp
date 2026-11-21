// Candidate for 0x006B8E70 CCCreature::AddWeaponAnimationTrees. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int unk10;
    int unk14;
    int unk18;
    wstring();
    ~wstring();
};
}

namespace NameRegistry {
class Entry40 {
public:
    int unk0;
    std::wstring first;
    std::wstring second;
    ~Entry40();
};
}

class CCCombatData {
public:
    NameRegistry::Entry40 GetVectorCopy_0x1C();
};

class CCItem;
class SlotItemLocation {
public:
    CCItem* ItemIn(int slot);
};

class Equipment {
public:
    char pad0[0x24];
    SlotItemLocation slots;
};

namespace SmartData {
template<class T> class Attribute {
public:
    int pad[4];
    T Get();
};
}

class CRules {
public:
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c);
};

class CCItem {
public:
    char pad0[0x464];
    unsigned short templateId;
};

extern CRules* g_rules;

class CCCreature {
public:
    char pad0[0xBE0];
    SmartData::Attribute<Equipment*> equipment;   // 0xBE0
    char pad1[0xC60 - 0xBF0];
    CCCombatData* combatData;                 // 0xC60
    void ApplyAnimationTree(int kind, void* name, char flag);
    void AddWeaponAnimationTrees(int kind);
};

// FUNCTION: 0x006B8E70
void CCCreature::AddWeaponAnimationTrees(int kind)
{
    Equipment* equip = equipment.Get();
    CCItem* item = equip->slots.ItemIn(0);
    if (item != 0)
    {
        std::wstring a;
        unsigned short id = item->templateId;
        g_rules->GetString(6, id, 0x8bf8fc78, &a);
        if (a.unk14 != 0)
        {
            ApplyAnimationTree(kind, &a, 0);
        }
        std::wstring b;
        unsigned short id2 = item->templateId;
        g_rules->GetString(6, id2, 0x543cc507, &b);
        if (b.unk14 != 0)
        {
            ApplyAnimationTree(kind, &b, 0);
        }
    }
    CCCombatData* data = combatData;
    ApplyAnimationTree(kind, &data->GetVectorCopy_0x1C().first, 0);
    data = combatData;
    ApplyAnimationTree(kind, &data->GetVectorCopy_0x1C().second, 0);
}
