#include "CreatureAbilities.h"
#include "AbilityInstance.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include "CClientExoApp.h"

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

// From src/Game/0x00629F90_CreatureAbilities_GetInstanceList.cpp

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
