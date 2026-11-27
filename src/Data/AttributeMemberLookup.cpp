#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "TlkString.h"

namespace SmartData {
class NullAttribute;
extern NullAttribute g_nullAttribute;
} // namespace SmartData

// FUNCTION: 0x006F0DC0
template <>
void *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString> >,
                     SmartData::IndexedMemberLookup>::FindMember(unsigned int
                                                                     id) {
  T *array = GetValueAddress();
  size_t index = id;
  if (array->size() > index) {
    return static_cast<void *>(&(*array)[index]);
  }
  return &g_nullAttribute;
}
