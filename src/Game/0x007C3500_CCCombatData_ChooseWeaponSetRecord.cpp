// Candidate for 0x007C3500 CCCombatData::ChooseWeaponSetRecord.

#pragma auto_inline(off)
#pragma inline_depth(0)
#include "CItem.h"

typedef std::wstring& (std::wstring::*StringAssign)(const std::wstring&);
#define assignString (&std::wstring::operator=)


class StringPairEntry {
public:
    StringPairEntry& operator=(const StringPairEntry& source);
};

class CCItem {
public:
    int GetBaseItemType();
    char pad0[0x440];
    CItem itemBase;
};

class SlotItemLocation {
public:
    CCItem* ItemIn(int which);
};

namespace SmartData {
class Attribute {
public:
    Attribute* Get();
    char pad0[0x24];
    SlotItemLocation slot;
};
}

class CCCombatData {
public:
    static int s_weaponSetNone;
    static int s_weaponSetTW;
    static StringPairEntry s_weaponSetOW;
    static StringPairEntry s_weaponSetWS;
    static StringPairEntry s_weaponSetDW;
    static void __stdcall ChooseWeaponSetRecord(void* outRecord, void* equipment);
};

struct WeaponSetRec {
    int id;
    std::wstring name;
    std::wstring label;
};

extern std::wstring DAT_00C38C08;
extern std::wstring DAT_00C38C24;
extern std::wstring DAT_00C38CBC;
extern std::wstring DAT_00C38CD8;

// FUNCTION: 0x007C3500
void __stdcall CCCombatData::ChooseWeaponSetRecord(void* outRecord, void* equipment)
{
    WeaponSetRec* r = (WeaponSetRec*)outRecord;
    r->id = s_weaponSetNone;
    (r->name.*assignString)(DAT_00C38C08);
    (r->label.*assignString)(DAT_00C38C24);
    SmartData::Attribute* a = ((SmartData::Attribute*)equipment)->Get();
    CCItem* item = a->slot.ItemIn(0);
    if (item != 0) {
        if (item->GetBaseItemType() == 2) {
            if (item->itemBase.IsTwoHanded()) {
                r->id = s_weaponSetTW;
                (r->name.*assignString)(DAT_00C38CBC);
                (r->label.*assignString)(DAT_00C38CD8);
                return;
            }
            a = ((SmartData::Attribute*)equipment)->Get();
            item = a->slot.ItemIn(1);
            if (item != 0) {
                int t = item->GetBaseItemType();
                if (t == 3) {
                    ((StringPairEntry*)outRecord)->operator=(s_weaponSetWS);
                    return;
                }
                if (t == 2) {
                    ((StringPairEntry*)outRecord)->operator=(s_weaponSetDW);
                    return;
                }
                return;
            }
            ((StringPairEntry*)outRecord)->operator=(s_weaponSetOW);
        }
    }
}
