#include "SmartData/Attribute.h"

// FUNCTION: 0x006EB090
template <>
double SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetNumber()
{
    return (double)Get();
}
