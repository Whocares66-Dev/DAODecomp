#include "CreatureAbilities.h"
#include "AbilityInstance.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "Stub.h"

using ECBase::ECString;

extern ECString g_emptyString;

class CCModule {
public:
    ECString ForScript_GetName();
};

static inline const wchar_t& characterOrTerminator(const ECString& text, ECString::size_type index)
{
    if (index <= text.size())
        return text[index];
    return text[text.size()];
}

extern CClientExoApp* g_clientExoApp;

unsigned int GetAbilityType(int abilityId, int flag);

// FUNCTION: 0x00629F90
SmartData::Attribute<ECBase::ECDynArray<AbilityInstance*> >* CreatureAbilities::GetInstanceList(unsigned int abilityType)
{
    switch (abilityType) {
    case 3:
        return &this->skills;
    case 2:
        return &this->spells;
    case 4:
        return &this->itemAbilities;
    case 1:
        return &this->talents;
    default:
        return &this->talents;
    }
}

// From src/Game/0x0062A3B0_CreatureAbilities_GetModuleListWithCurrent.cpp
// FUNCTION: 0x0062A3B0
ECString CreatureAbilities::GetModuleListWithCurrent()
{
    ECString name = g_clientExoApp->GetModule()->ForScript_GetName();
    if (moduleList.find(name, 0) == ECString::npos) {
        if (moduleList != &g_emptyString && characterOrTerminator(moduleList, moduleList.size() - 1) != L';') {
            struct ModuleListSeparator : ECString {
                __forceinline ModuleListSeparator() : ECString(";") {}
            };
            moduleList = moduleList + ModuleListSeparator();
        }
        return moduleList + name + L";";
    }
    return moduleList;
}

// FUNCTION: 0x0062AA80
bool CreatureAbilities::CanUseItem(int abilityId, void* creature, void* tag)
{
    bool result = false;
    if (creature != 0) {
        AbilityInstance* ai = (AbilityInstance*)((AbilityInstance*)this)->FindInList(abilityId, ((Stub*)GetInstanceList(4))->GetAddress_0xC(), (ECBase::ECString *)(tag));
        if (ai != 0) {
            unsigned int id = ai->sourceItem.Get();
            void* item = g_clientExoApp->GetItemById(id);
            if (item != 0) {
                result = ((CCCreature*)creature)->ForScript_CanUseItem((CCItem *)(item));
            }
        }
    }
    return result;
}

// FUNCTION: 0x0062AF50
void CreatureAbilities::DetachInstanceCooldown(int abilityId, int type, void* tag)
{
    AbilityInstance* ai = (AbilityInstance*)((AbilityInstance*)this)->FindInList(abilityId, ((Stub*)GetInstanceList(type))->GetAddress_0xC(), (ECBase::ECString *)(tag));
    if (ai != 0) {
        ai->SetCooldownEntry(0);
    }
}

// FUNCTION: 0x0062AF90
void* CreatureAbilities::FindInstance(int abilityId, void* itemTag)
{
    unsigned int abilityType = GetAbilityType(abilityId, 0);
    if (abilityType == 0) {
        return 0;
    }
    return ((AbilityInstance*)this)->FindInList(abilityId, ((Stub*)GetInstanceList(abilityType))->GetAddress_0xC(), (ECBase::ECString *)(itemTag));
}

// From src/Game/0x0062AFD0_CreatureAbilities_SetInstanceError.cpp
// FUNCTION: 0x0062AFD0
void CreatureAbilities::SetInstanceError(int abilityId, int errorStrRef, void* itemTag)
{
    AbilityInstance* inst = (AbilityInstance*)FindInstance(abilityId, itemTag);
    if (inst != 0) {
        inst->isError.Set(errorStrRef != -1);
        inst->error.Set(errorStrRef);
    }
}
