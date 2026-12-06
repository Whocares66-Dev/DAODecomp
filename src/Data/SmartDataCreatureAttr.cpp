#include "PCH/DataPCH.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "PRCInstalledContent.h"

// FUNCTION: 0x006AF070
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>::HasMember(unsigned int key)
{
    T *array = GetValueAddress();
    T::value_type *first = array->RawFirst();
    const unsigned int count = first == 0 ? 0 : static_cast<unsigned int>(array->RawLast() - first);
    return key < count;
}

void EmitSmartDataCreatureAttrSpecializations(void *p)
{
    typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>
        EmitAttrT_200;
    static_cast<EmitAttrT_200 *>(p)->EmitAttrT_200::HasMember(static_cast<unsigned int>(0));
}
