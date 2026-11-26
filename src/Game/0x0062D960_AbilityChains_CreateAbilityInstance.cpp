#include "AbilityChains.h"
#include "AbilityInstance.h"
#include "CreatureAbilities.h"
#include "GuiAbilityRecords.h"
#include "ECBase/ECString.h"
#include "ResRef.h"

int __cdecl GetAbilityType(unsigned int ability, int hint);

// FUNCTION: 0x0062D960
AbilityInstance* AbilityChains::CreateAbilityInstance(unsigned int abilityId, int hint, const ECBase::ECString& itemTag, ResRef* resRef)
{
    AbilityInstance* result = 0;
    hint = GetAbilityType(abilityId, hint);
    Ability* found = GuiAbilityRecords::Find(abilityId);
    if (found != 0) {
        result = new AbilityInstance();
        result->abilityTemplate.Set(found);
        result->sourceItemTag.Set(itemTag);
        result->refTemplate.GetValueAddress()->Assign(resRef->ToCString());
        result->refTemplate.NotifyObservers();
        ((AbilityInstance*)this)->ReadItemDisplay(result, resRef);
        SmartData::Attribute<ECBase::ECDynArray<AbilityInstance*> >* list = ((CreatureAbilities*)this)->GetInstanceList(hint);
        list->GetValueAddress()->push_back(result);
        list->NotifyObservers();
    }
    return result;
}
