#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "AbilityInstance.h"

typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> AbilityAttribute;

// FUNCTION: 0x0073FD60 ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup>>::Contains
// FUNCTION: 0x00765C80 std::_Find<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup>*>
template bool ECBase::ECDynArray<AbilityAttribute>::Contains(const AbilityAttribute &);
