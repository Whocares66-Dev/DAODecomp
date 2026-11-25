#include "SmartData/Attribute.h"

// FUNCTION: 0x004985F0
template <>
double SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetNumber()
{
    return (double)(int)Get();
}
