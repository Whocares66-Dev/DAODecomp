#include "AbilityInstance.h"
#include "Ability.h"
#include "CooldownEntry.h"
#include "ECBase/ECDynArray.h"
#include "ItemTemplate.h"

template <> std::vector<AbilityInstance *>::size_type std::vector<AbilityInstance *>::size() const;

// These scalar constructors copy the initial value without letting its address
// escape.
template <> __declspec(noalias) SmartData::Attribute<int>::Attribute(const int &) throw();
template <> __declspec(noalias) SmartData::Attribute<unsigned int>::Attribute(const unsigned int &) throw();
template <>
__declspec(noalias) SmartData::Attribute<Ability *, SmartData::PointerMemberLookup>::Attribute(
    Ability *const &) throw();
template <>
__declspec(noalias) SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::Attribute(const unsigned int &) throw();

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
                 itemTag->EqualsNoCase(instance->sourceItemTag.GetValueAddress())))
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
