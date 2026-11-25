#include "SmartData/Attribute.h"

void __cdecl ParseUIntFromWString(void* text, unsigned int* out);  // 0x004B19E0

// FUNCTION: 0x004B1B80
template <>
void SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    unsigned int value = Get();
    ParseUIntFromWString(text, &value);
    Set(value);
}
