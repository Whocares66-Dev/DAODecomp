#include "SmartData/Attribute.h"

// FUNCTION: 0x004A97F0
template <>
double SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetNumber()
{
    unsigned int v = (unsigned int)Get();
    return (double)v;
}
