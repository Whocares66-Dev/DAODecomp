#include "SmartData/Attribute.h"

#include "Stub.h"

// FUNCTION: 0x00478230
template <>
double SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetNumber()
{
    char v = ((Stub*)this)->GetByte_0xC();
    if (v != 0) {
        return 1.0;
    }
    return 0.0;
}
