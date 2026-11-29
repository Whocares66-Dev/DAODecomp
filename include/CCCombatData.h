#pragma once
// CCCombatData: promoted from the generated draft; offsets and size asserted
// below (sizeof 0x78). sizeof 0x78 (structs.csv / matched files), 0 virtual
// slots own, 0 overrides.
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "WeaponSetRecord.h"
#include "CombatTreeSetRecord.h"
#include "ThreatTable.h"
#include <stddef.h>
class CGameEffect;
class Equipment;
class StringPairEntry;

class CCCombatData
{
  public:
    CCCombatData();                                               // 0x007C37A0
    void ChooseWeaponSetRecord(void *outRecord, void *equipment); // 0x007C3500: thiscall without reading ecx
                                                                  // (RefreshWeaponStyleTrees 0x006B8D40 loads
                                                                  // ecx with combatData before the call)
    void ClearTargetIfGone();                                     // 0x007C3490
    CGameEffect *FindImpactEffect(unsigned int id);               // 0x007C36E0
    void *ForScript_GetAttackImpactDamageEffect(void *id);        // 0x007C3770
    float RangedSightOffset(
        SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> *equipment); // 0x007C3680
    void SetWeaponSetRecord(const CombatTreeSetRecord &record); // 0x007C3600: RefreshWeaponStyleTrees 0x006B8D40
                                                                // passes the record CombatTreeSetRecord's ctor
                                                                // 0x006A4450 built
    void SetWeaponsDrawn(unsigned char drawn, int which);       // 0x007C33D0
    void StoreImpactEffect(CGameEffect *effect);                // 0x007C3840
    unsigned char WeaponsDrawn();                               // 0x007C34C0
    int *GetVectorCopy_0x1C(void *out);                         // folded Stub::GetVectorCopy_0x1C (0x00616C20)
    WeaponSetRecord GetWeaponSetRecord();                       // the same folded copy of weaponSetRecord (0x00616C20),
                                                                // returned by value
    CombatTreeSetRecord GetCombatTreeSetRecord();               // 0x00616C20 (folded copy of weaponSetRecord)
    ~CCCombatData();                                            // 0x007C38D0

    static int s_weaponSetNone;
    static const StringPairEntry s_weaponSetOW;
    static const StringPairEntry s_weaponSetWS;
    static int s_weaponSetTW;
    static const StringPairEntry s_weaponSetDW;

    int combatState;                                 // +0x0 structs.csv
    unsigned int attackTargetId;                     // +0x4
    unsigned char mainHandDrawn;                     // +0x8, SetWeaponsDrawn stores the argument byte directly
    unsigned char offHandDrawn;                      // +0x9
    unsigned char templateWeaponsDrawn;              // +0xA
    char pad_000B[0x1];                              // +0xB
    ThreatTable threatTable;                         // +0xC (0x10 bytes): ScriptCommand::CLEARENEMYTHREAT
                                                     // 0x00659F80 and GETTHREATVALUEBYOBJECTID 0x0065A140
                                                     // call ThreatTable::ForScript_* on combatData+0xC
    CombatTreeSetRecord weaponSetRecord;             // +0x1C structs.csv
    int unk58;                                       // +0x58
    int weaponStyle;                                 // +0x5C
    int aimLoopDuration;                             // +0x60
    int attackDuration;                              // +0x64
    ECBase::ECDynArray<CGameEffect *> impactEffects; // +0x68
};
typedef char CCCombatData_off_combatState[offsetof(CCCombatData, combatState) == 0x0 ? 1 : -1];
typedef char CCCombatData_off_attackTargetId[offsetof(CCCombatData, attackTargetId) == 0x4 ? 1 : -1];
typedef char CCCombatData_off_mainHandDrawn[offsetof(CCCombatData, mainHandDrawn) == 0x8 ? 1 : -1];
typedef char CCCombatData_off_offHandDrawn[offsetof(CCCombatData, offHandDrawn) == 0x9 ? 1 : -1];
typedef char CCCombatData_off_templateWeaponsDrawn[offsetof(CCCombatData, templateWeaponsDrawn) == 0xA ? 1 : -1];
typedef char CCCombatData_off_threatTable[offsetof(CCCombatData, threatTable) == 0xC ? 1 : -1];
typedef char CCCombatData_off_weaponSetRecord[offsetof(CCCombatData, weaponSetRecord) == 0x1C ? 1 : -1];
typedef char CCCombatData_off_unk58[offsetof(CCCombatData, unk58) == 0x58 ? 1 : -1];
typedef char CCCombatData_off_weaponStyle[offsetof(CCCombatData, weaponStyle) == 0x5C ? 1 : -1];
typedef char CCCombatData_off_aimLoopDuration[offsetof(CCCombatData, aimLoopDuration) == 0x60 ? 1 : -1];
typedef char CCCombatData_off_attackDuration[offsetof(CCCombatData, attackDuration) == 0x64 ? 1 : -1];
typedef char CCCombatData_off_impactEffects[offsetof(CCCombatData, impactEffects) == 0x68 ? 1 : -1];
typedef char CCCombatData_size[sizeof(CCCombatData) == 0x78 ? 1 : -1];
