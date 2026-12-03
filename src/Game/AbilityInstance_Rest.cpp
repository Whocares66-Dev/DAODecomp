#include "AbilityInstance.h"
#include "Ability.h"
#include "CooldownEntry.h"
#include "ECBase/ECDynArray.h"
#include "ItemTemplate.h"

template __declspec(noinline) std::vector<AbilityInstance *>::size_type std::vector<AbilityInstance *>::size() const;

// FUNCTION: 0x0062A1B0
void AbilityInstance::ReadItemDisplay(AbilityInstance *instance, ResRef *itemTemplate)
{
    int abilityId;
    ECBase::ECString description;
    ItemTemplate::ReadDisplay(*reinterpret_cast<const CResRef *>(itemTemplate),
                              instance->sourceItemName.GetValueAddress(), instance->itemIcon.GetValueAddress(),
                              &description, &abilityId);
}

// FUNCTION: 0x0062A300
AbilityInstance *AbilityInstance::FindInList(int abilityId, ECBase::ECDynArray<AbilityInstance *> *instanceList,
                                             ECBase::ECString *itemTag)
{
    unsigned int i = 0;
    if (instanceList->size() > 0)
    {
        do
        {
            AbilityInstance *instance = (*instanceList)[i];
            if (instance != 0 && instance->abilityTemplate.Get() != 0 &&
                instance->abilityTemplate.Get()->abilityId.Get() == abilityId &&
                (itemTag == 0 || itemTag->size() == 0 ||
                 itemTag->EqualsNoCase(*instance->sourceItemTag.GetValueAddress())))
            {
                return instance;
            }
            ++i;
        } while (i < instanceList->size());
    }
    return 0;
}

static __forceinline void RemoveNamedAttribute(SmartData::IAttribute *attributes, const ECBase::ECString &name)
{
    attributes->RemoveMember(attributes->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}
