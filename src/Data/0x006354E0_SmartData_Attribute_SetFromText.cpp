#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"

// FUNCTION: 0x006354E0
template<>
void SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    ECBase::ECDynArray<unsigned int> local(*GetValueAddress());
    SmartData::ArrayFromText(text, &local);
    Set(local);
}
