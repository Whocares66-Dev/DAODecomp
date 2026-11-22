// The string layout header declares the wide-pointer assignment but omits
// the out-of-line copy assignment. Supply that overload alongside it here
// so MSVC does not synthesize a shallow copy of the string storage.
#define operator operator=(const wstring&); wstring& operator
#include "CombatTreeSetRecord.h"
#undef operator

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
