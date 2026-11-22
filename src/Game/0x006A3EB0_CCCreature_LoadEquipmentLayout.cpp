// Candidate for 0x006A3EB0 CCCreature::LoadEquipmentLayout. Check: python tools/daocheck.py <this file>

#include "C2DASource.h"
#include "ECBase/ECString.h"
// CRules embeds an older, shorter table declaration.
#define C2DASource CRulesC2DASource
#include "CRules.h"
#undef C2DASource
#pragma inline_depth(0)
#pragma strict_gs_check(on)

extern CRules* g_rules;

class AttrU {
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
    virtual void Set(unsigned int v);
    int pad[3];
};

class AttrB {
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
    virtual void Set(bool v);
    int pad[3];
};

class CCCreature {
public:
    virtual void vf0();
    char pad0[0xB8 - 4];
    ECBase::ECString tagStr;
    char pad1[0x634 - 0xB8 - sizeof(ECBase::ECString)];
    AttrU equipmentLayout;      // 0x634
    AttrB canSwitchWeaponSets;  // 0x644
    char pad2[0xCB0 - 0x654];
    unsigned int equippableSlotMask;  // 0xCB0

    void LoadEquipmentLayout();
};

// FUNCTION: 0x006A3EB0
void CCCreature::LoadEquipmentLayout()
{
    CCCreature* self = this;
    C2DASource* table = reinterpret_cast<C2DASource*>(g_rules->gdaStore->FindTable(0xa1));
    if (table)
    {
        struct { int flag; int count; int layout; } values;
        // Slot 0x14 returns the row count; the verified header still types vf14 as void.
        values.count = reinterpret_cast<int (__thiscall *)(C2DASource*)>((*reinterpret_cast<void***>(table))[5])(table);
        for (int row = 0; row < values.count; ++row)
        {
            std::wstring str;
            table->GetStringByRowIndex(row, 0x88578372, &str);
            if (tagStr == reinterpret_cast<const ECBase::ECString&>(str) || row == 0)
            {
                table->GetIntByRowIndex(row, 0x35a753c0, &values.layout);
                table->GetIntByRowIndex(row, 0xaf79ba5c, &values.flag);
                equipmentLayout.Set(values.layout);
                canSwitchWeaponSets.Set(values.flag != 0);
                table->GetIntByRowIndex(row, 0xbf749e61, (int*)&equippableSlotMask);
            }
        }
    }
}
