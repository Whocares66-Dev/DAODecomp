#pragma once
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "ECBase/ECHashMap.h"
#include "Messages/ClassInfo.h"
#include <stddef.h>
#include <vector>
#include "TlkString.h"
#include "CResRef.h"
#include "CreatureProperties.h"
#include "StringMap.h"
class AbilityInstance;

#ifdef GetClassName
#undef GetClassName // winuser.h macro: would rename CCCreatureStats::GetClassName to GetClassNameA/W
#endif

namespace Gff4
{
class Template;
class BlockRef;
class RootedFile;
} // namespace Gff4
typedef ECBase::ECDynArray<unsigned int> AbilityList;
class CCCreature;
class CCItem;
class CResGFF;
class CooldownManager;
class CreatureAbilities;
class CCCreatureStats : public SmartData::SmartObject
{
  public:
    virtual ~CCCreatureStats(); // slot 4, 0x0071DDC0
    virtual int LoadFromTemplate(CResGFF *gff, unsigned int *structure,
                                 unsigned int flags); // new slot 5, matched, 0x0071F520
    CCCreatureStats(CCCreature *c);                   // 0x0071E940
    // matched methods not in the vtable listing above (exact signatures)
    void AddAbility(unsigned int ability, int unused,
                    unsigned int itemId);                   // 0x0071EAC0
    void AddModifier(unsigned int id, float value, int a3); // 0x0071B2D0
    void AddToCurrent(int property, float value, int flag); // 0x0071B370
    void ApplyItemStats(CCItem *item, float scale);         // 0x0071B3C0
    void ApplyPassive(unsigned int ability, int condition,
                      bool apply);                     // 0x0071B600
    static unsigned int BuildCPS1Template(Gff4::RootedFile *file); // 0x0062D6D0
    int CanUseAbility(unsigned int ability, int *out,
                      const ECBase::ECString *name); // 0x0071CE90
    void CheckModalAbilities(char autoCancel, unsigned int ability,
                             char shapechange);         // 0x0071DEE0
    bool ClassHasMana();                                // 0x0071A060
    CooldownManager *Cooldowns();                       // 0x0071CA00
    int CountAbilities(unsigned int type, int guiType); // 0x0071A2F0
    static void DefineCPS1Schema(Gff4::Template *templateDef,
                                 Gff4::RootedFile *file); // 0x0062D550
    void EnsureCreatureAbilities();                       // 0x0071CCD0
    void FindAbilityChains(int a, int b);                 // 0x00719A90
    int ForScript_CanUseConditionedAbility(unsigned int ability, int maxValue,
                                           int *out);            // 0x0071C310
    void ForScript_CharGen_ClearAbilityList(unsigned int param); // 0x0071F160
    void ForScript_Engine_SetModalAbilityGUI(unsigned int id, int status,
                                             bool quiet); // 0x0071DA90
    int ForScript_GetBackgroundDefaultsIndex();           // 0x0071BE90
    static __forceinline int ForScript_GetBackgroundDefaultsIndex(CCCreatureStats *stats)
    {
        return stats->ForScript_GetBackgroundDefaultsIndex();
    }
    void ForScript_GetConditionedAbilities(std::vector<unsigned int> *out,
                                           int conditions); // 0x0071DD10
    int ForScript_GetQuickslot(int key);                    // 0x0071C620
    float ForScript_GetRemainingCooldown(unsigned int a,
                                         ECBase::ECString * b); // 0x0071CE60
    void ForScript_SetAutoLevelUp(int value);             // 0x00719B10
    AbilityInstance *GetAbilityGuiInfo(int ability, ECBase::ECString *tag);      // 0x00719A70
    bool GetAbilityList(AbilityList *out, unsigned int type,
                        int onlyCooling);    // 0x0071D920
    ECBase::ECDynArray<unsigned int> *GetAbilityVector(int abilityType); // 0x007199D0
    ECBase::ECDynArray<unsigned int> *GetAbilityList(int abilityType);   // 0x007199F0
    unsigned int GetAutoLevelUp();           // 0x0071A1F0
    int GetBackground();                     // 0x0071AFB0
    int GetClass();                          // 0x0071B010
    ECBase::ECString GetClassName();         // 0x00719F90
    int GetRacialType();                     // 0x00719EA0
    unsigned int GetWeaponStyleCondition();  // 0x0071A0C0
    void GuiAbilitiesAddIfNotOwner(unsigned int arg,
                                   CCCreature *creature);          // 0x00719B30
    void GuiAbilitiesRemoveIfOwner(int arg, CCCreature *creature); // 0x00719B50
    bool HasAbility(unsigned int ability, int abilityType);  // 0x0071BEC0
    bool HasAbilitySource(int ability, ECBase::ECString *a2, int a3);    // 0x0071C0A0
    unsigned char HasActiveBlendTreeAbility();               // 0x0071A530
    bool HasActiveModalAbility(unsigned int ability);        // 0x0066DD60
    bool IsAbilityAvailable(unsigned int ability);           // 0x0071BEF0
    unsigned int IsModeOn(int ability);                      // 0x0071A1A0
    unsigned char IsQuickbarLocked();                        // 0x0071A1D0
    void LoadFromStruct(Gff4::BlockRef *structure);          // 0x0071EDC0
    void LoadTemplateAbilityList(CResGFF *gff, unsigned int *structure,
                                 int type);                    // 0x0071ECD0
    void LoadTemplateAbilityLists(CResGFF *gff, unsigned int *structure); // 0x0071F1F0
    void NotifyPropertyChanged(int property, float oldValue,
                               int flag);                        // 0x00719A00
    void PublishQuickslotReasons();                              // 0x0071D2B0
    void QueueAbilityAcquiredEvent(int ability, int a2, int a3); // 0x0071A450
    void ReapplyAnimationTrees();                                // 0x0071C990
    void ReapplyPassivesForCondition();                          // 0x0071B970
    void RebuildQuickbar();                                      // 0x00719AB0
    void RefreshCreatureAttributes();                            // 0x0071E300
    void RefreshQueuedAbilities();                               // 0x0071E1D0
    void RefreshQuickslotUsable(unsigned char all);              // 0x0071D1B0
    void RegisterAttributes();                                   // 0x0071A940
    void RegisterCreatureAbilitiesAttributes();                  // 0x0071AB10
    void RemoveAbility(unsigned int ability, int type, ECBase::ECString *tag,
                       int mode);                          // 0x0071EF00 (the tag is copied into an
                                                           // ECString with ECString::operator= 0x004C2AB0)
    void RemoveQueuedAbilityCommands(int ability);         // 0x0071E0D0
    static unsigned int __cdecl SaveSchema(Gff4::RootedFile *builder); // 0x0071DE50
    static void __cdecl SaveSchema_Fields(Gff4::Template *builder,
                                          Gff4::RootedFile *file);        // 0x0071DDE0
    void SaveToStruct(Gff4::BlockRef *builder);               // 0x0071BA40
    void SetAbilityGuiAttribute(int ability, int value);      // 0x00719A40
    void SetBase(unsigned int id, float value, int flag);     // 0x0071B230
    void SetClass(int classId);                               // 0x0071B070
    void SetClassHasMana(int param_1);                        // 0x0071A070
    void SetClassName(int classId);                           // 0x00719FC0
    void SetCooldown(int ability, float duration, ECBase::ECString *tag); // 0x0071DCE0
    void SetCurrent(unsigned int id, float value, int flag);  // 0x0071B320
    void SetModifier(unsigned int id, float value, int flag); // 0x0071B280
    void SetQuickbarLocked(unsigned char locked);             // 0x00719AC0
    void SetQuickslot(unsigned int slot, int ability, ECBase::ECString tag,
                      CResRef templ);              // 0x0071F230
    void SetQuickslotBar(int bar);                 // 0x00719AE0
    void SetRacialType(int race);                  // 0x00719EB0
    void TickCooldowns(float dt);                  // 0x0071CA70
    void UnregisterAttributes();                   // 0x00719B70
    void UpdateQuickbarUsable();                   // 0x0071D4A0
    void UpdateRegeneration(int delta, bool flag); // 0x0071B0E0
    // data members at their structs.csv offsets; the bytes between stay unkNNN
    // until a function proves them
    int regenerationAccumulatorMs; // +0x58
    CCCreature *creature;          // +0x5C
    unsigned char startingPackage; // +0x60
    unsigned char unk61[0x3];
    int perceptionClass;                       // +0x64
    float perceptionRange;                     // +0x68
    SmartData::Attribute<bool> classHasMana;   // +0x6C
    SmartData::Attribute<TlkString> className; // +0x7C
    SmartData::Attribute<int> race;            // +0xB0
    SmartData::Attribute<TlkString> raceName;  // +0xC0
    CooldownManager *cooldowns;                // +0xF4
    // ECBase::ECDynArray<int>::s_default (0x00C2A8D4) is read in
    // HasActiveBlendTreeAbility, SaveToStruct, ForScript_GetConditionedAbilities
    ECBase::ECDynArray<int> activeModalAbilities;    // +0xF8
    StringMap<int, ECBase::ECString> animationTrees; // +0x108
    ECBase::ECDynArray<unsigned int> talents[4];     // +0x150 (talents, spells, skills, itemAbilities)
    CreatureProperties properties;                   // +0x190
    CreatureAbilities *creatureAbilities;            // +0x1B4
    int appliedStyleCondition;                       // +0x1B8
    int quickbarCursor;                              // +0x1BC
    static const unsigned char s_abilityListEnabled[4];
    static const unsigned int s_abilityListFieldIds[4];
};

typedef char CCCreatureStats_regenerationAccumulatorMs_at_0x58
    [offsetof(CCCreatureStats, regenerationAccumulatorMs) == 0x58 ? 1 : -1];
typedef char CCCreatureStats_creature_at_0x5C[offsetof(CCCreatureStats, creature) == 0x5C ? 1 : -1];
typedef char CCCreatureStats_startingPackage_at_0x60[offsetof(CCCreatureStats, startingPackage) == 0x60 ? 1 : -1];
typedef char CCCreatureStats_perceptionClass_at_0x64[offsetof(CCCreatureStats, perceptionClass) == 0x64 ? 1 : -1];
typedef char CCCreatureStats_perceptionRange_at_0x68[offsetof(CCCreatureStats, perceptionRange) == 0x68 ? 1 : -1];
typedef char CCCreatureStats_classHasMana_at_0x6C[offsetof(CCCreatureStats, classHasMana) == 0x6C ? 1 : -1];
typedef char CCCreatureStats_className_at_0x7C[offsetof(CCCreatureStats, className) == 0x7C ? 1 : -1];
typedef char CCCreatureStats_race_at_0xB0[offsetof(CCCreatureStats, race) == 0xB0 ? 1 : -1];
typedef char CCCreatureStats_raceName_at_0xC0[offsetof(CCCreatureStats, raceName) == 0xC0 ? 1 : -1];
typedef char CCCreatureStats_cooldowns_at_0xF4[offsetof(CCCreatureStats, cooldowns) == 0xF4 ? 1 : -1];
typedef char
    CCCreatureStats_activeModalAbilities_at_0xF8[offsetof(CCCreatureStats, activeModalAbilities) == 0xF8 ? 1 : -1];
typedef char CCCreatureStats_animationTrees_at_0x108[offsetof(CCCreatureStats, animationTrees) == 0x108 ? 1 : -1];
typedef char CCCreatureStats_talents_at_0x150[offsetof(CCCreatureStats, talents) == 0x150 ? 1 : -1];
typedef char CCCreatureStats_properties_at_0x190[offsetof(CCCreatureStats, properties) == 0x190 ? 1 : -1];
typedef char CCCreatureStats_creatureAbilities_at_0x1B4[offsetof(CCCreatureStats, creatureAbilities) == 0x1B4 ? 1 : -1];
typedef char
    CCCreatureStats_appliedStyleCondition_at_0x1B8[offsetof(CCCreatureStats, appliedStyleCondition) == 0x1B8 ? 1 : -1];
typedef char CCCreatureStats_quickbarCursor_at_0x1BC[offsetof(CCCreatureStats, quickbarCursor) == 0x1BC ? 1 : -1];
typedef char CCCreatureStats_size_0x1C0[sizeof(CCCreatureStats) == 0x1C0 ? 1 : -1];
