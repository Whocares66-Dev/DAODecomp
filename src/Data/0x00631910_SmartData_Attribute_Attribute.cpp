#include "SmartData/ObjectIDArrayMemberLookup.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/NullAttribute.h"

// FUNCTION: 0x00631910
template<>
SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
