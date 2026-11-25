#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

class ClassRank;

// FUNCTION: 0x006AEFE0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ClassRank*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ClassRank*> >::GetMemberName(GetValueAddress(), key);
}