#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

class Response;

// FUNCTION: 0x0068EDC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Response*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Response*> >::GetMemberName(GetValueAddress(), key);
}