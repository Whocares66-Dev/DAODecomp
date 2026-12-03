#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

class AbilityInstance;
typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> AbilityAttribute;
typedef SmartData::Attribute<unsigned int> UnsignedAttribute;
typedef SmartData::Attribute<float> FloatAttribute;

// Out of line in the exe (0x00478290); its body is visible to this unit, so
// operator== keeps the first value on the FPU stack across the second call.
template <> inline __declspec(noinline) float SmartData::Attribute<float>::Get() const throw()
{
    return this->value;
}

// FUNCTION: 0x00765C80 std::_Find<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup>*>
// FUNCTION: 0x0073FD60
template <> bool ECBase::ECDynArray<AbilityAttribute>::Contains(const AbilityAttribute &value)
{
    return std::find(begin(), end(), value) != end();
}

// FUNCTION: 0x00768B80
template <> int ECBase::ECDynArray<UnsignedAttribute>::IndexOf(const UnsignedAttribute &value)
{
    iterator found = std::find(begin(), end(), value);
    if (found == end())
    {
        return -1;
    }
    return found - begin();
}

// FUNCTION: 0x007B2930 std::_Find<SmartData::Attribute<float>*>
// FUNCTION: 0x007B4A60
template <> int ECBase::ECDynArray<FloatAttribute>::IndexOf(const FloatAttribute &value)
{
    iterator found = std::find(begin(), end(), value);
    if (found == end())
    {
        return -1;
    }
    return found - begin();
}

// FUNCTION: 0x007B1CA0 SmartData::operator==<float>
template bool SmartData::operator==(const FloatAttribute &, const FloatAttribute &);
