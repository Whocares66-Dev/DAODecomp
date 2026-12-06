#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

typedef ECBase::ECDynArray<SmartData::Attribute<unsigned int> > UnsignedAttributeArray;
template <> __forceinline UnsignedAttributeArray::~ECDynArray()
{
}

// FUNCTION: 0x0076B830 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<unsigned int>>>
template void SmartData::ArrayFromText<UnsignedAttributeArray>(void *, UnsignedAttributeArray *);
