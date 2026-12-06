#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "AbilityInstance.h"
#include "QueuedAbility.h"
#include "SmartData/Attribute.h"

using SmartData::Attribute;

typedef Attribute<AbilityInstance *, SmartData::PointerMemberLookup> AbilityAttribute;

// FUNCTION: 0x0062B0C0 ECBase::ECDynArray<QueuedAbility>::Contains
template bool ECBase::ECDynArray<QueuedAbility>::Contains(const QueuedAbility &);

// FUNCTION: 0x0062B140 ECBase::ECDynArray<QueuedAbility>::IndexOf
template int ECBase::ECDynArray<QueuedAbility>::IndexOf(const QueuedAbility &);

// FUNCTION: 0x0062CD70 ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup> >::ECDynArray
template ECBase::ECDynArray<AbilityAttribute>::ECDynArray(const ECBase::ECDynArray<AbilityAttribute> &);

// FUNCTION: 0x0062CDD0 ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup> >::operator=
template ECBase::ECDynArray<AbilityAttribute> &ECBase::ECDynArray<AbilityAttribute>::operator=(
    const ECBase::ECDynArray<AbilityAttribute> &);

// FUNCTION: 0x0062D0E0 ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup> >::ECDynArray
template ECBase::ECDynArray<AbilityAttribute>::ECDynArray(unsigned int);

// FUNCTION: 0x0062D160 ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup> >::Resize
template void ECBase::ECDynArray<AbilityAttribute>::Resize(unsigned int);

// FUNCTION: 0x0062D2A0 ECBase::ECDynArray<QueuedAbility>::ECDynArray
template ECBase::ECDynArray<QueuedAbility>::ECDynArray(unsigned int);
