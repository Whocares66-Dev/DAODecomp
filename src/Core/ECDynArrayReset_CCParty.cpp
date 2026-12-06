#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

typedef ECBase::ECDynArray<SmartData::Attribute<bool> > BoolAttributeArray;
template <> __forceinline BoolAttributeArray::~ECDynArray()
{
}

typedef ECBase::ECDynArray<unsigned int> UIntArray;
template __declspec(noinline) std::vector<unsigned int>::~vector();
template <> __forceinline UIntArray::~ECDynArray()
{
}

// FUNCTION: 0x00634DB0
template <> inline __declspec(noinline) void SmartData::ArrayFromText<UIntArray>(void *, UIntArray *destination)
{
    *destination = UIntArray(0);
}

extern __declspec(selectany) void (*const g_emit_ArrayFromText_UIntArray)(void *, UIntArray *) =
    &SmartData::ArrayFromText<UIntArray>;

// FUNCTION: 0x006362E0 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<bool>>>
template void SmartData::ArrayFromText<BoolAttributeArray>(void *, BoolAttributeArray *);
