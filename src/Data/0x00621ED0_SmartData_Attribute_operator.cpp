#include "SmartData/Attribute.h"

// FUNCTION: 0x00621ED0
template <>
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>& SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::operator+=(int amount)
{
    Set(Get() + amount);
    return *this;
}
