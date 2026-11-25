#include "SmartData/Attribute.h"

// FUNCTION: 0x005DDC10
template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromAttribute(void* other)
{
    Attribute* source = (Attribute*)other;
    int* tag = source->GetTypeTag();
    if (GetTypeTag() == tag) {
        Set(source->Get());
        return true;
    }
    return false;
}
