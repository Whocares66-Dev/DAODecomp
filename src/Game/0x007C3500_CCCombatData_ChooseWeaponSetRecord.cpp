// Candidate for 0x007C3500 CCCombatData::ChooseWeaponSetRecord.

#pragma auto_inline(off)
#pragma inline_depth(0)
#include "CCItem.h"

typedef ECBase::ECString& (ECBase::ECString::*StringAssign)(const ECBase::ECString&);
#define assignString ((StringAssign)&ECBase::ECString::operator=)


class StringPairEntry {
public:
    StringPairEntry& operator=(const StringPairEntry& source);
};

class SlotItemLocation {
public:
    CCItem* ItemIn(int which);
};

class EquipmentView {
public:
    EquipmentView* Get();
    char pad0[0x24];
    SlotItemLocation slot;
};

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
    ECBase::ECString name;
    ECBase::ECString label;
};

extern ECBase::ECString DAT_00C38C08;
extern ECBase::ECString DAT_00C38C24;
extern ECBase::ECString DAT_00C38CBC;
extern ECBase::ECString DAT_00C38CD8;

// FUNCTION: 0x007C3500
void __stdcall CCCombatData::ChooseWeaponSetRecord(void* outRecord, void* equipment)
{
    WeaponSetRec* r = (WeaponSetRec*)outRecord;
    r->id = s_weaponSetNone;
    (r->name.*assignString)(DAT_00C38C08);
    (r->label.*assignString)(DAT_00C38C24);
    EquipmentView* a = ((EquipmentView*)equipment)->Get();
    CCItem* item = a->slot.ItemIn(0);
    if (item != 0) {
        if (item->GetBaseItemType() == 2) {
            if (item->IsTwoHanded()) {
                r->id = s_weaponSetTW;
                (r->name.*assignString)(DAT_00C38CBC);
                (r->label.*assignString)(DAT_00C38CD8);
                return;
            }
            a = ((EquipmentView*)equipment)->Get();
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
