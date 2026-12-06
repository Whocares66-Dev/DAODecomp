#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

typedef ECBase::ECDynArray<SmartData::Attribute<short> > ShortAttributeArray;
template <>
inline __declspec(noinline) short SmartData::Attribute<short, SmartData::NoMemberLookup>::Get() const throw()
{
    return this->value;
}
template <> __forceinline ShortAttributeArray::~ECDynArray()
{
}

// FUNCTION: 0x006B9C40 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<short>>>
template void SmartData::ArrayFromText<ShortAttributeArray>(void *, ShortAttributeArray *);
