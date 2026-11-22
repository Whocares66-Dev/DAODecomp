#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

class Combat {
public:
    int MergeAttackResults(int a, int b);
};

class CCCombatData {
public:
    int pad0[0x5C / 4];
    int weaponStyle;   // 0x5C
};

class CCCreature {
public:
    int pad0[0xC60 / 4];
    CCCombatData* combatData;   // 0xC60
    void* GetMainHandAttackRecord();
    void* GetOffHandAttackRecord();
    int GetWeaponStyle();
    bool GetSwingResults(int* result, int* wieldMask);
};

// stand-in body of 0x006A3C30 (already matched elsewhere)
int CCCreature::GetWeaponStyle()
{
    CCCombatData* pCVar1 = combatData;
    if (pCVar1 != 0) {
        return pCVar1->weaponStyle;
    }
    return 0;
}

// FUNCTION: 0x006A40D0
bool CCCreature::GetSwingResults(int* result, int* wieldMask)
{
    unsigned mainType = 0;
    unsigned offType = 0;
    void* mainRec = GetMainHandAttackRecord();
    if (mainRec != 0)
    {
        mainType = *(int*)mainRec;
    }
    void* offRec = GetOffHandAttackRecord();
    if (offRec != 0)
    {
        offType = *(int*)offRec;
    }
    if (mainType != 0 || offType != 0)
    {
        _ReadWriteBarrier();
        if (mainType != 4 && offType != 4)
    {
        if (mainType == 2)
        {
            mainType = 1;
        }
        if (offType == 2)
        {
            offType = 1;
        }
        *wieldMask = 3;
        if (GetWeaponStyle() == 2)
        {
            unsigned mask = (offType == 9);
            mask |= (offType == 3);
            mask |= (offType == 1);
            mask += mask;
            mask |= (mainType == 9);
            mask |= (mainType == 3);
            mask |= (mainType == 1);
            *wieldMask = mask;
        }
        Combat* combat = (Combat*)this;
        int merged = combat->MergeAttackResults(mainType, offType);
        *result = merged;
        return true;
    }
    }
    return false;
}
