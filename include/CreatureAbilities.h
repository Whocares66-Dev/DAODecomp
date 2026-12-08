#pragma once
#include "QueuedAbility.h"
// CreatureAbilities: a creature's abilities, quickbars and chains (0x1B4 bytes,
// constructor 0x0062E460). sizeof 0x1B4 (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Map.h"
#include <string>
#include <vector>
#include <stddef.h>
#include "AbilityGUIInfo.h"
#include "AbilityInstance.h"
class CooldownEntry;
class AbilityGUIInfo;
class AbilityInstance;
class CCCreature;
typedef ECBase::ECDynArray<QueuedAbility> QueuedAbilityList;
class QuickslotEntry;
namespace ECBase
{
class ECString;
}
namespace Gff4
{
class BlockRef;
}

class CreatureAbilities
{
  public:
    void AddInstancesToStats(unsigned int abilityType,
                             CCCreature *creature); // 0x0062A8A0
    bool CanUseItem(int abilityId, CCCreature *creature,
                    ECBase::ECString *tag); // 0x0062AA80
    void ClearQuickslot(int slot);          // 0x0062C0F0
    CreatureAbilities();                    // 0x0062E460
    void DetachInstanceCooldown(int abilityId, int type,
                                ECBase::ECString *tag);          // 0x0062AF50
    AbilityInstance *FindInstance(int abilityId, ECBase::ECString *itemTag); // 0x0062AF90
    AbilityInstance *FindInList(int abilityId, ECBase::ECDynArray<AbilityInstance *> *instanceList,
                                ECBase::ECString *itemTag); // 0x0062A300
    SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup> *GetInstanceList(
        unsigned int abilityType);               // 0x00629F90
    ECBase::ECString GetModuleListWithCurrent(); // 0x0062A3B0
    void ReadItemDisplay(AbilityInstance *instance, const ResRef *itemTemplate); // 0x0062A1B0
    AbilityInstance *CreateAbilityInstance(unsigned int abilityId, int hint, const ECBase::ECString &itemTag,
                                           const ResRef *resRef); // 0x0062D960
    bool HasItemAbilitySource(int abilityId, ECBase::ECString *itemTag,
                              int itemId);                          // 0x0062AA20
    bool HasQuickslotFor(int abilityId, ECBase::ECString *itemTag); // 0x0062ACA0
    int NextFreeQuickslot(int from);                                // 0x0062AD80
    void RebuildMovieQuickSlots();                                  // 0x0062E680
    void RefreshReadyFlags(QueuedAbilityList *list);                // 0x0062E7D0
    void RemoveAbility(int abilityId, int type, ECBase::ECString *itemTag); // 0x0062CF60
    void RemoveInstancesFromStats(unsigned int abilityType,
                                  CCCreature *creature); // 0x0062A980
    void RemoveQuickslotsFor(int abilityId,
                             ECBase::ECString *itemTag); // 0x0062BFA0
    void SaveQuickbars(Gff4::BlockRef *saveStruct);      // 0x0062B1E0
    void SetInstanceError(int abilityId, int errorStrRef,
                          ECBase::ECString *itemTag); // 0x0062AFD0
    ~CreatureAbilities();                             // 0x0062D380
    // 0x0062B020 (<int, QuickslotEntry *>): deletes every value, then clears the map; the map in ecx
    template <class K, class V> static void __fastcall DeleteAndClearMap(std::map<K, V> &map);
    ECBase::ECString GetModuleOverrideListWithCurrent(); // 0x0062A560
    void LoadQuickbars(Gff4::BlockRef *saveStruct);      // 0x0062C3D0
    void AddOrUpdateInstance(int abilityId, int type, unsigned int itemId,
                             CooldownEntry *cooldown); // 0x0062D760

    SmartData::Attribute<bool> quickbarLocked; // +0x0 structs.csv
    typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> QuickslotAttribute;
    typedef ECBase::ECDynArray<QuickslotAttribute> QuickslotArray;
    SmartData::Attribute<QuickslotArray, SmartData::IndexedMemberLookup> quickSlots; // +0x10 structs.csv
    bool quickslotsDirty;                                                            // +0x2C
    char pad_002D[0x3];                    // +0x2D nothing proves a field here
    SmartData::Attribute<int> autoLevelUp; // +0x30
    SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>
        spells; // +0x40 structs.csv
    SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>
        talents; // +0x5C structs.csv
    SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>
        skills; // +0x78 structs.csv
    SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>
        itemAbilities; // +0x94 structs.csv
    SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>
        talentChains; // +0xB0 structs.csv
    SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>
        spellChains; // +0xCC structs.csv
    SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>
        skillChains;                         // +0xE8 structs.csv
    ECBase::ECString moduleList;             // +0x104
    ECBase::ECString moduleOverrideList;     // +0x120
    QueuedAbilityList lastQueuedAbilities;   // +0x13C
    Map<int, QuickslotEntry *> quickbars[5]; // +0x14C
    int activeQuickbar;                      // +0x1B0
};
typedef char CreatureAbilities_off_quickbarLocked[offsetof(CreatureAbilities, quickbarLocked) == 0x0 ? 1 : -1];
typedef char CreatureAbilities_off_quickSlots[offsetof(CreatureAbilities, quickSlots) == 0x10 ? 1 : -1];
typedef char CreatureAbilities_off_quickslotsDirty[offsetof(CreatureAbilities, quickslotsDirty) == 0x2C ? 1 : -1];
typedef char CreatureAbilities_off_autoLevelUp[offsetof(CreatureAbilities, autoLevelUp) == 0x30 ? 1 : -1];
typedef char CreatureAbilities_off_spells[offsetof(CreatureAbilities, spells) == 0x40 ? 1 : -1];
typedef char CreatureAbilities_off_talents[offsetof(CreatureAbilities, talents) == 0x5C ? 1 : -1];
typedef char CreatureAbilities_off_skills[offsetof(CreatureAbilities, skills) == 0x78 ? 1 : -1];
typedef char CreatureAbilities_off_itemAbilities[offsetof(CreatureAbilities, itemAbilities) == 0x94 ? 1 : -1];
typedef char CreatureAbilities_off_talentChains[offsetof(CreatureAbilities, talentChains) == 0xB0 ? 1 : -1];
typedef char CreatureAbilities_off_spellChains[offsetof(CreatureAbilities, spellChains) == 0xCC ? 1 : -1];
typedef char CreatureAbilities_off_skillChains[offsetof(CreatureAbilities, skillChains) == 0xE8 ? 1 : -1];
typedef char CreatureAbilities_off_moduleList[offsetof(CreatureAbilities, moduleList) == 0x104 ? 1 : -1];
typedef char
    CreatureAbilities_off_moduleOverrideList[offsetof(CreatureAbilities, moduleOverrideList) == 0x120 ? 1 : -1];
typedef char
    CreatureAbilities_off_lastQueuedAbilities[offsetof(CreatureAbilities, lastQueuedAbilities) == 0x13C ? 1 : -1];
typedef char CreatureAbilities_off_quickbars[offsetof(CreatureAbilities, quickbars) == 0x14C ? 1 : -1];
typedef char CreatureAbilities_off_activeQuickbar[offsetof(CreatureAbilities, activeQuickbar) == 0x1B0 ? 1 : -1];
typedef char CreatureAbilities_size[sizeof(CreatureAbilities) == 0x1B4 ? 1 : -1];
