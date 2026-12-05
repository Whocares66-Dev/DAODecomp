#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "AbilityInstance.h"

typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> AbilityAttribute;

typedef SmartData::Attribute<unsigned int> UnsignedAttribute;

typedef SmartData::Attribute<float> FloatAttribute;

// Out of line in the exe (0x00478290); its body is visible to this unit, so
// operator== keeps the first value on the FPU stack across the second call.
template <> inline __declspec(noinline) float SmartData::Attribute<float>::Get() const throw()
{
    return this->value;
}

// FUNCTION: 0x0073FD60 ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup>>::Contains
// FUNCTION: 0x00765C80 std::_Find<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup>*>
template bool ECBase::ECDynArray<AbilityAttribute>::Contains(const AbilityAttribute &);

// FUNCTION: 0x00768B80 ECBase::ECDynArray<SmartData::Attribute<unsigned int>>::IndexOf
template int ECBase::ECDynArray<UnsignedAttribute>::IndexOf(const UnsignedAttribute &);

// FUNCTION: 0x007B1CA0 SmartData::operator==<float>
template bool SmartData::operator==(const FloatAttribute &, const FloatAttribute &);

// FUNCTION: 0x007B2930 std::_Find<SmartData::Attribute<float>*>
// FUNCTION: 0x007B4A60 ECBase::ECDynArray<SmartData::Attribute<float>>::IndexOf
template int ECBase::ECDynArray<FloatAttribute>::IndexOf(const FloatAttribute &);
