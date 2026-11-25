#include "SmartData/Attribute.h"

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttribute;

// FUNCTION: 0x006A45F0
template <>
bool IntAttribute::SetFromAttribute(void* other)
{
    IntAttribute* o = (IntAttribute*)other;
    int* a = o->GetTypeTag();
    int* b = this->GetTypeTag();
    if (b == a) {
        Set(o->Get());
        return true;
    }
    return false;
}