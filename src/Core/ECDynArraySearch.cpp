#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

class AbilityInstance;
typedef SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup> AbilityAttribute;

template<> AbilityAttribute* std::_Find(AbilityAttribute*, AbilityAttribute*, const AbilityAttribute&);

// FUNCTION: 0x0073FD60
template<> bool ECBase::ECDynArray<AbilityAttribute>::Contains(const AbilityAttribute& value)
{
    return std::find(begin(), end(), value) != end();
}
