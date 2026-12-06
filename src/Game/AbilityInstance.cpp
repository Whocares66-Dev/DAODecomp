#include "PCH/GamePCH.h"
#include "AbilityInstance.h"
#include "Ability.h"
#include "CooldownEntry.h"
#include "ECBase/ECDynArray.h"

// These scalar constructors copy the initial value without letting its address
// escape.
template <> __declspec(noalias) SmartData::Attribute<int>::Attribute(const int &) throw();

// Defined in src/Game/CCCreatureTextHelpers.cpp (folds with 0x006BFB00).
template <> ECBase::ECString SmartData::Attribute<Ability *, SmartData::PointerMemberLookup>::GetText();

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

// FUNCTION: 0x0075A010 SmartData::Attribute<Ability *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x0075A040 SmartData::Attribute<Ability *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

template <> ECBase::ECString SmartData::Attribute<Ability *, SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    ECBase::ECString::AssignInt(reinterpret_cast<int>(Get()), &result);
    return result;
}
