#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

class AbilityInstance;
typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>
    AbilityAttribute;
typedef SmartData::Attribute<unsigned int> UnsignedAttribute;
typedef SmartData::Attribute<float> FloatAttribute;

template <>
AbilityAttribute *std::_Find(AbilityAttribute *, AbilityAttribute *,
                             const AbilityAttribute &);
template <>
UnsignedAttribute *std::_Find(UnsignedAttribute *, UnsignedAttribute *,
                              const UnsignedAttribute &);
template <>
FloatAttribute *std::_Find(FloatAttribute *, FloatAttribute *,
                           const FloatAttribute &);

// FUNCTION: 0x0073FD60
template <>
bool ECBase::ECDynArray<AbilityAttribute>::Contains(
    const AbilityAttribute &value) {
  return std::find(begin(), end(), value) != end();
}

// FUNCTION: 0x00768B80
template <>
int ECBase::ECDynArray<UnsignedAttribute>::IndexOf(
    const UnsignedAttribute &value) {
  iterator found = std::find(begin(), end(), value);
  if (found == end()) {
    return -1;
  }
  return found - begin();
}

// FUNCTION: 0x007B4A60
template <>
int ECBase::ECDynArray<FloatAttribute>::IndexOf(const FloatAttribute &value) {
  iterator found = std::find(begin(), end(), value);
  if (found == end()) {
    return -1;
  }
  return found - begin();
}
