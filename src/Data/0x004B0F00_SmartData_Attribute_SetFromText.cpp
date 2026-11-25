#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x004B0F00
template <>
void SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    ECBase::ECDynArray<int> local(*GetValueAddress());
    ECBase::ECDynArray<int>::Reset((int)text, &local);
    Set(local);
}
