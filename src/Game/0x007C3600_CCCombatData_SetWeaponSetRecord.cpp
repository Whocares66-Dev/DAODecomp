#include "CombatTreeSetRecord.h"

class CCCombatData {
public:
    char pad0[0x1c];
    CombatTreeSetRecord weaponSetRecord;
    int unk58;
    int weaponStyle;
    static int s_weaponSetOW;
    static int s_weaponSetWS;
    static int s_weaponSetTW;
    static int s_weaponSetDW;
    void SetWeaponSetRecord(void* record);
};

// FUNCTION: 0x007C3600
void CCCombatData::SetWeaponSetRecord(void* record)
{
    CombatTreeSetRecord* rec = (CombatTreeSetRecord*)record;
    weaponSetRecord.weaponSet = rec->weaponSet;
    weaponSetRecord.name = rec->name;
    weaponSetRecord.desc = rec->desc;
    int id = weaponSetRecord.weaponSet;
    if (id == s_weaponSetWS || id == s_weaponSetOW) {
        weaponStyle = 1;
        return;
    }
    if (id == s_weaponSetDW) {
        weaponStyle = 2;
        return;
    }
    weaponStyle = ((id != s_weaponSetTW) - 1) & 3;
}
