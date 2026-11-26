#include "ECBase/ECDynArray.h"
#include "CCCreatureStats.h"
#include "CRules.h"
#include "CCCreature.h"
#include "CCItem.h"
#include "CItem.h"
#include "CClientExoApp.h"
#include "CooldownManager.h"
#include "Gff4/RootedFile.h"

extern CRules* g_rules;
class CCCreatureStats;

class CreatureAbilities {
public:
    void* FindInstance(int abilityId, void* itemTag);
};

class AbilityGuiInfo {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void SetGuiValue(int value);
};

class CreatureAbilityInstance {
public:
    char pad0[0x68];
    AbilityGuiInfo guiInfo;
};

namespace AbilityChains {
void Find(void* stats, int a, int b);
}

class CResGFF {
public:
    int GetList(void* outList, void* structHandle, char* label);
    unsigned int GetListCount(void* list);
    int GetListElement(unsigned int* outStruct, void* list, unsigned int index);
    int ReadFieldINT(unsigned int* structHandle, char* label, int* success, int defaultValue);
};

// From src/Game/0x007199D0_CCCreatureStats_GetAbilityVector.cpp
// FUNCTION: 0x007199D0
void* CCCreatureStats::GetAbilityVector(int abilityType)
{
    unsigned idx = abilityType - 1;
    if (idx < 4) {
        return (char*)this + (idx + 0x15) * 16;
    }
    return &talents;
}

// From src/Game/0x00719FC0_CCCreatureStats_SetClassName.cpp
// FUNCTION: 0x00719FC0
void CCCreatureStats::SetClassName(int classId)
{
    unsigned int id = 0;
    if (g_rules->GetInt(3, classId, 0x3273f70d, (int*)&id) == true)
        className.Set(LocString(id));
}

// From src/Game/0x0071A0C0_CCCreatureStats_GetWeaponStyleCondition.cpp
// FUNCTION: 0x0071A0C0
unsigned int CCCreatureStats::GetWeaponStyleCondition()
{
    int mainType = 0;
    int offType = 0;
    unsigned int condition = 0xff;

    if (creature != 0) {
        void* mainHandId = (void*)0xffffffff;
        void* offHandId = (void*)0xffffffff;
        creature->GetHandItems(&mainHandId, &offHandId);

        CCItem* mainHand = g_clientExoApp->GetItemById((unsigned int)mainHandId);
        CCItem* offHand = g_clientExoApp->GetItemById((unsigned int)offHandId);
        if (mainHand != 0) {
            mainType = mainHand->GetBaseItemType();
        }
        if (offHand != 0) {
            offType = offHand->GetBaseItemType();
        }

        if (mainType == 6 || mainType == 5) {
            condition = 0x10;
        } else if (mainType == 2 && offType == 0) {
            condition = mainHand->IsTwoHanded() ? 4 : 1;
        } else if (mainType == 2 && offType == 3) {
            condition = 2;
        } else if (mainType == 2 && offType == 2) {
            condition = 8;
        } else {
            condition = 0xff;
        }
    }
    return condition;
}

// From src/Game/0x0071CA00_CCCreatureStats_Cooldowns.cpp
// FUNCTION: 0x0071CA00
void* CCCreatureStats::Cooldowns() {
    if (cooldowns == 0) {
        cooldowns = new CooldownManager(this);
    }
    return cooldowns;
}

// From src/Game/0x0071DE50_CCCreatureStats_SaveSchema.cpp
// FUNCTION: 0x0071DE50
unsigned int __cdecl CCCreatureStats::SaveSchema(void* builder)
{
    Gff4::Template t(0x31535243);
    CCCreatureStats::SaveSchema_Fields(&t, (unsigned char)(unsigned int)builder);
    return ((Gff4::RootedFile*)builder)->AddTemplate(&t);
}

// From src/Game/0x0071E940_CCCreatureStats_CCCreatureStats.cpp
// FUNCTION: 0x0071E940
CCCreatureStats::CCCreatureStats(CCCreature* c)
    : regenerationAccumulatorMs(0),
      creature(c),
      startingPackage(0),
      perceptionClass(9),
      perceptionRange(0.0f),
      classHasMana(false),
      className(TlkString(0u)),
      race(0),
      raceName(TlkString(0u)),
      cooldowns(0),
      activeModalAbilities(0),
      animationTrees(0)
{
    creatureAbilities = 0;
    appliedStyleCondition = 0xff;
    quickbarCursor = 0;
    RegisterAttributes();
}

// From src/Game/0x0071F1F0_CCCreatureStats_LoadTemplateAbilityLists.cpp
// FUNCTION: 0x0071F1F0
void CCCreatureStats::LoadTemplateAbilityLists(void* gff, void* structure) {
    LoadTemplateAbilityList(gff, structure, 2);
    LoadTemplateAbilityList(gff, structure, 1);
    LoadTemplateAbilityList(gff, structure, 3);
}

// From src/Game/0x00719A40_CCCreatureStats_SetAbilityGuiAttribute.cpp
// FUNCTION: 0x00719A40
void CCCreatureStats::SetAbilityGuiAttribute(int ability, int value) {
    CreatureAbilities* abilities = creatureAbilities;
    if (abilities) {
        CreatureAbilityInstance* inst = (CreatureAbilityInstance*)abilities->FindInstance(ability, 0);
        if (inst) {
            inst->guiInfo.SetGuiValue(value);
        }
    }
}

// From src/Game/0x00719A90_CCCreatureStats_FindAbilityChains.cpp
// FUNCTION: 0x00719A90
void CCCreatureStats::FindAbilityChains(int a, int b) {
    AbilityChains::Find(this, a, b);
}

// From src/Game/0x0071ECD0_CCCreatureStats_LoadTemplateAbilityList.cpp
// FUNCTION: 0x0071ECD0
void CCCreatureStats::LoadTemplateAbilityList(void* gff, void* structure, int type) {
    char* label = 0;
    char* label_00 = 0;
    CResGFF* g = (CResGFF*)gff;
    if (type == 2) {
        label = "SpellList";
        label_00 = "SpellNumber";
    } else if (type == 1) {
        label = "TalentList";
        label_00 = "TalentNumber";
    } else if (type == 3) {
        label = "SkillList";
        label_00 = "SkillID";
    }
    CCCreatureStats* self = this;
    char local_18[20];
    unsigned int local_20;
    int local_1c;
    int iVar1 = g->GetList(local_18, structure, label);
    if (iVar1 != 0) {
        unsigned int index = 0;
        unsigned int uVar2 = g->GetListCount(local_18);
        if (uVar2 > 0) {
            do {
                iVar1 = g->GetListElement(&local_20, local_18, index);
                if (iVar1 != 0) {
                    uVar2 = g->ReadFieldINT(&local_20, label_00, &local_1c, -1);
                    if (uVar2 != 0xffffffff) {
                        self->AddAbility(uVar2, type, -1);
                    }
                }
                index = index + 1;
                uVar2 = g->GetListCount(local_18);
            } while (index < uVar2);
        }
    }
}
