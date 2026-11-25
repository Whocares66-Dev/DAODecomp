namespace String {
void __cdecl IntToText(int* value, void* out);
}

#include "SmartData/Attribute.h"

// FUNCTION: 0x00413400
template <>
void* SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    int value = Get();
    String::IntToText(&value, out);
    return out;
}
