#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"

// FUNCTION: 0x00631A10
template <>
void* SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return this->ObjectIDArrayMemberLookup<ECBase::ECDynArray<unsigned int>>::GetMemberName(GetValueAddress(), key);
}
