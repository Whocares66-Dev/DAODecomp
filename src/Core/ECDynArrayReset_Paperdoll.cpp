#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

typedef ECBase::ECDynArray<SmartData::Attribute<float> > FloatAttributeArray;
template <> __forceinline FloatAttributeArray::~ECDynArray()
{
}

// FUNCTION: 0x007B7960 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<float>>>
template void SmartData::ArrayFromText<FloatAttributeArray>(void *, FloatAttributeArray *);
