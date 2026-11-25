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
#include "CreatureProperties.h"

namespace Gff4 { class Template; class BlockRef; class RootedFile; }
class AbilityList;
class CCCreature;
class CResGFF;
class CooldownManager;
class CreatureAbilities;
class CCCreatureStats : public SmartData::SmartObject {
public:
    virtual ~CCCreatureStats();  // slot 4, 0x0071DDC0
    virtual int LoadFromTemplate(CResGFF* gff, unsigned int* structure, unsigned int flags);  // new slot 5, matched, 0x0071F520
    // matched methods not in the vtable listing above (exact signatures)
    void AddAbility(unsigned int ability, int unused, unsigned int itemId);  // 0x0071EAC0
    void AddModifier(unsigned int id, float value, int a3);  // 0x0071B2D0
    void AddToCurrent(int property, float value, int flag);  // 0x0071B370
    static unsigned int BuildCPS1Template(void* file);  // 0x0062D6D0
    int CanUseAbility(unsigned int ability, int* out, std::wstring* name);  // 0x0071CE90
    void ClassHasMana();  // 0x0071A060
    void* Cooldowns();  // 0x0071CA00
    int CountAbilities(unsigned int type, int guiType);  // 0x0071A2F0
    static void DefineCPS1Schema(Gff4::Template* templateDef, Gff4::RootedFile* file);  // 0x0062D550
    void EnsureCreatureAbilities();  // 0x0071CCD0
    void FindAbilityChains(int a, int b);  // 0x00719A90
    void ForScript_CharGen_ClearAbilityList(unsigned int param);  // 0x0071F160
    void ForScript_Engine_SetModalAbilityGUI(unsigned int id, int status, bool quiet);  // 0x0071DA90
    static int __fastcall ForScript_GetBackgroundDefaultsIndex(CCCreatureStats* stats);  // 0x0071BE90
    void ForScript_GetConditionedAbilities(std::vector<unsigned int>* out, int conditions);  // 0x0071DD10
    int ForScript_GetQuickslot(int key);  // 0x0071C620
    float ForScript_GetRemainingCooldown(unsigned int a, unsigned int b);  // 0x0071CE60
    void ForScript_SetAutoLevelUp(int value);  // 0x00719B10
    void* GetAbilityGuiInfo(int ability, int flag);  // 0x00719A70
    bool GetAbilityList(AbilityList* out, unsigned int type, int onlyCooling);  // 0x0071D920
    void* GetAbilityVector(int abilityType);  // 0x007199D0
    unsigned int GetAutoLevelUp();  // 0x0071A1F0
    int GetBackground();  // 0x0071AFB0
    int GetClass();  // 0x0071B010
    int GetRacialType();  // 0x00719EA0
    void* GetStringAttr_0x7C(void* out);  // 0x00719F90
    unsigned int GetWeaponStyleCondition();  // 0x0071A0C0
    void GuiAbilitiesAddIfNotOwner(unsigned int arg, void* creature);  // 0x00719B30
    void GuiAbilitiesRemoveIfOwner(int arg, void* creature);  // 0x00719B50
    bool HasAbility(unsigned int ability, int abilityType);  // 0x0071BEC0
    bool HasAbilitySource(int ability, void* a2, int a3);  // 0x0071C0A0
    unsigned char HasActiveBlendTreeAbility();  // 0x0071A530
    bool HasActiveModalAbility(unsigned int ability);  // 0x0066DD60
    bool IsAbilityAvailable(unsigned int ability);  // 0x0071BEF0
    unsigned int IsModeOn(int ability);  // 0x0071A1A0
    unsigned char IsQuickbarLocked();  // 0x0071A1D0
    void LoadFromStruct(Gff4::BlockRef* structure);  // 0x0071EDC0
    void LoadTemplateAbilityList(void* gff, void* structure, int type);  // 0x0071ECD0
    void LoadTemplateAbilityLists(void* gff, void* structure);  // 0x0071F1F0
    void NotifyPropertyChanged(int property, float oldValue, int flag);  // 0x00719A00
    void PublishQuickslotReasons();  // 0x0071D2B0
    void QueueAbilityAcquiredEvent(int ability, int a2, int a3);  // 0x0071A450
    void ReapplyAnimationTrees();  // 0x0071C990
    void ReapplyPassivesForCondition();  // 0x0071B970
    void RebuildQuickbar();  // 0x00719AB0
    void RefreshQueuedAbilities();  // 0x0071E1D0
    void RefreshQuickslotUsable(unsigned char all);  // 0x0071D1B0
    void RegisterAttributes();  // 0x0071A940
    void RegisterCreatureAbilitiesAttributes();  // 0x0071AB10
    void RemoveAbility(unsigned int ability, int type, ECBase::ECString* tag, int mode);  // 0x0071EF00 (the tag is copied into an ECString with ECString::operator= 0x004C2AB0)
    void RemoveQueuedAbilityCommands(int ability);  // 0x0071E0D0
    static unsigned int __cdecl SaveSchema(void* builder);  // 0x0071DE50
    static void __cdecl SaveSchema_Fields(void* builder, unsigned char flag);  // 0x0071DDE0
    void SaveToStruct(Gff4::BlockRef* builder);  // 0x0071BA40
    void SetAbilityGuiAttribute(int ability, int value);  // 0x00719A40
    void SetBase(unsigned int id, float value, int flag);  // 0x0071B230
    void SetClass(int classId);  // 0x0071B070
    void SetClassHasMana(int param_1);  // 0x0071A070
    void SetClassName(int classId);  // 0x00719FC0
    void SetCooldown(int ability, float duration, void* tag);  // 0x0071DCE0
    void SetCurrent(unsigned int id, float value, int flag);  // 0x0071B320
    void SetModifier(unsigned int id, float value, int flag);  // 0x0071B280
    void SetQuickbarLocked(unsigned char locked);  // 0x00719AC0
    void SetQuickslotBar(int bar);  // 0x00719AE0
    void SetRacialType(int race);  // 0x00719EB0
    void TickCooldowns(float dt);  // 0x0071CA70
    void UnregisterAttributes();  // 0x00719B70
    void UpdateQuickbarUsable();  // 0x0071D4A0
    void UpdateRegeneration(int delta, bool flag);  // 0x0071B0E0
    // data members at their structs.csv offsets; the bytes between stay unkNNN until a function proves them
    int regenerationAccumulatorMs;  // +0x58
    CCCreature* creature;  // +0x5C
    unsigned char startingPackage;  // +0x60
    unsigned char unk61[0x3];
    int perceptionClass;  // +0x64
    float perceptionRange;  // +0x68
    SmartData::Attribute<bool> classHasMana;  // +0x6C
    SmartData::Attribute<TlkString> className;  // +0x7C
    SmartData::Attribute<int> race;  // +0xB0
    SmartData::Attribute<TlkString> raceName;  // +0xC0
    CooldownManager* cooldowns;  // +0xF4
    // ECBase::ECDynArray<unsigned int>::VectorContains 0x008663A0 is called on +0xF8 (GuiFSCommand::IsModalAbilityActive
    // 0x00716346, CCCreatureStats::HasActiveModalAbility 0x0066DD60)
    ECBase::ECDynArray<unsigned int> activeModalAbilities;  // +0xF8
    unsigned char animationTrees[0x48];  // +0x108 (a StringMap<?>, type not declared yet)
    ECBase::ECDynArray<unsigned int> talents;  // +0x150
    ECBase::ECDynArray<unsigned int> spells;  // +0x160
    ECBase::ECDynArray<unsigned int> skills;  // +0x170
    ECBase::ECDynArray<unsigned int> itemAbilities;  // +0x180
    CreatureProperties properties;  // +0x190
    CreatureAbilities* creatureAbilities;  // +0x1B4
    int appliedStyleCondition;  // +0x1B8
    int quickbarCursor;  // +0x1BC
};

typedef char CCCreatureStats_regenerationAccumulatorMs_at_0x58[offsetof(CCCreatureStats, regenerationAccumulatorMs) == 0x58 ? 1 : -1];
typedef char CCCreatureStats_creature_at_0x5C[offsetof(CCCreatureStats, creature) == 0x5C ? 1 : -1];
typedef char CCCreatureStats_startingPackage_at_0x60[offsetof(CCCreatureStats, startingPackage) == 0x60 ? 1 : -1];
typedef char CCCreatureStats_perceptionClass_at_0x64[offsetof(CCCreatureStats, perceptionClass) == 0x64 ? 1 : -1];
typedef char CCCreatureStats_perceptionRange_at_0x68[offsetof(CCCreatureStats, perceptionRange) == 0x68 ? 1 : -1];
typedef char CCCreatureStats_classHasMana_at_0x6C[offsetof(CCCreatureStats, classHasMana) == 0x6C ? 1 : -1];
typedef char CCCreatureStats_className_at_0x7C[offsetof(CCCreatureStats, className) == 0x7C ? 1 : -1];
typedef char CCCreatureStats_race_at_0xB0[offsetof(CCCreatureStats, race) == 0xB0 ? 1 : -1];
typedef char CCCreatureStats_raceName_at_0xC0[offsetof(CCCreatureStats, raceName) == 0xC0 ? 1 : -1];
typedef char CCCreatureStats_cooldowns_at_0xF4[offsetof(CCCreatureStats, cooldowns) == 0xF4 ? 1 : -1];
typedef char CCCreatureStats_activeModalAbilities_at_0xF8[offsetof(CCCreatureStats, activeModalAbilities) == 0xF8 ? 1 : -1];
typedef char CCCreatureStats_animationTrees_at_0x108[offsetof(CCCreatureStats, animationTrees) == 0x108 ? 1 : -1];
typedef char CCCreatureStats_talents_at_0x150[offsetof(CCCreatureStats, talents) == 0x150 ? 1 : -1];
typedef char CCCreatureStats_spells_at_0x160[offsetof(CCCreatureStats, spells) == 0x160 ? 1 : -1];
typedef char CCCreatureStats_skills_at_0x170[offsetof(CCCreatureStats, skills) == 0x170 ? 1 : -1];
typedef char CCCreatureStats_itemAbilities_at_0x180[offsetof(CCCreatureStats, itemAbilities) == 0x180 ? 1 : -1];
typedef char CCCreatureStats_properties_at_0x190[offsetof(CCCreatureStats, properties) == 0x190 ? 1 : -1];
typedef char CCCreatureStats_creatureAbilities_at_0x1B4[offsetof(CCCreatureStats, creatureAbilities) == 0x1B4 ? 1 : -1];
typedef char CCCreatureStats_appliedStyleCondition_at_0x1B8[offsetof(CCCreatureStats, appliedStyleCondition) == 0x1B8 ? 1 : -1];
typedef char CCCreatureStats_quickbarCursor_at_0x1BC[offsetof(CCCreatureStats, quickbarCursor) == 0x1BC ? 1 : -1];
typedef char CCCreatureStats_size_0x1C0[sizeof(CCCreatureStats) == 0x1C0 ? 1 : -1];
