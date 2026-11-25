#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
class ModuleInfo;

// FUNCTION: 0x005D84A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ModuleInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<ModuleInfo*> >::GetMemberName(GetValueAddress(), index);
}
