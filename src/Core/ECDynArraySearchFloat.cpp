#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

typedef SmartData::Attribute<float> FloatAttribute;

// Out of line in the exe (0x00478290); its body is visible to this unit, so
// operator== keeps the first value on the FPU stack across the second call.
template <> inline __declspec(noinline) float SmartData::Attribute<float>::Get() const throw()
{
    return this->value;
}

// FUNCTION: 0x007B1CA0 SmartData::operator==<float>
template bool SmartData::operator==(const FloatAttribute &, const FloatAttribute &);

// FUNCTION: 0x007B2930 std::_Find<SmartData::Attribute<float>*>
// FUNCTION: 0x007B4A60 ECBase::ECDynArray<SmartData::Attribute<float>>::IndexOf
template int ECBase::ECDynArray<FloatAttribute>::IndexOf(const FloatAttribute &);
