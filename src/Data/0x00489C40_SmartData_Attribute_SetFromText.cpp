#include "SmartData/Attribute.h"

void __cdecl ParseBoolFromWString(void* text, bool* out);

// FUNCTION: 0x00489C40
template <>
void SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    bool value = Get();
    ParseBoolFromWString(text, &value);
    Set(value);
}
