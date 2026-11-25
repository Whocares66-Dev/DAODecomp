#include "SmartData/Attribute.h"

typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ShortAttribute;

namespace SmartData {
// FUNCTION: 0x0069FC20
bool operator==(ShortAttribute& a, ShortAttribute& b)
{
    return a.Get() == b.Get();
}
}