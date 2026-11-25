#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x005DFFF0
template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberCount()
{
    return this->value.InlineSize();
}
