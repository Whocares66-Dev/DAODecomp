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

// FUNCTION: 0x00759FA0
void AbilityInstance::ResetAttributes()
{
    sourceItem.Set(-1);
    status.Set(0);
    pendingActivation.Set(0);
}

// FUNCTION: 0x0075A0E0
AbilityInstance::~AbilityInstance()
{
}

// FUNCTION: 0x0075A230
AbilityInstance::AbilityInstance()
    : abilityTemplate(static_cast<Ability *>(0)), status(0), isError(0), error(-1), isWarning(0), warning(-1),
      sourceItem(-1), sourceItemTag(""), sourceItemName(ECBase::ECString()), refTemplate(""), itemIcon(""),
      pendingActivation(0), cooldownEntry(0)
{
    AddNamedMember(L"AbilityTemplate", &abilityTemplate);
    AddNamedMember(L"Status", &status);
    AddNamedMember(L"IsError", &isError);
    AddNamedMember(L"Error", &error);
    AddNamedMember(L"IsWarning", &isWarning);
    AddNamedMember(L"Warning", &warning);
    AddNamedMember(L"SourceItem", &sourceItem);
    AddNamedMember(L"SourceItemTag", &sourceItemTag);
    AddNamedMember(L"SourceItemName", &sourceItemName);
    AddNamedMember(L"RefTemplate", &refTemplate);
    AddNamedMember(L"ItemIcon", &itemIcon);
    AddNamedMember(L"PendingActivation", &pendingActivation);
}

static __forceinline void RemoveNamedAttribute(SmartData::IAttribute *attributes, const ECBase::ECString &name)
{
    attributes->RemoveMember(attributes->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

// FUNCTION: 0x0075A8A0
void AbilityInstance::SetCooldownEntry(CooldownEntry *entry)
{
    if (cooldownEntry != 0)
    {
        RemoveNamedAttribute(this, L"CooldownTime");
        RemoveNamedAttribute(this, L"CooldownPercentage");
    }
    cooldownEntry = entry;
    if (cooldownEntry != 0)
    {
        AddNamedMember(L"CooldownTime", &cooldownEntry->timeLeft);
        AddNamedMember(L"CooldownPercentage", &cooldownEntry->fractionLeft);
    }
}
