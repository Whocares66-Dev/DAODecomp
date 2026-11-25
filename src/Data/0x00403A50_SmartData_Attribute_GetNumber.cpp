#include "SmartData/Attribute.h"

// FUNCTION: 0x00403A50
template <>
double SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetNumber()
{
    return (double)Get();
}
