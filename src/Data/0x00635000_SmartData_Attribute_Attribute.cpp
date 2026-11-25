#include "SmartData/ObjectIDArrayMemberLookup.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x00635000
template<>
SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const ECBase::ECDynArray<unsigned int>& value) : InternalStorage<ECBase::ECDynArray<unsigned int>>(value)
{
}
