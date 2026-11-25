#include "SmartData/Attribute.h"

// FUNCTION: 0x006EB0B0
template <>
bool SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromAttribute(void* other)
{
    Attribute* source = (Attribute*)other;
    int* a = source->GetTypeTag();
    int* b = this->GetTypeTag();
    if (b == a)
    {
        Set(source->Get());
        return true;
    }
    return false;
}
