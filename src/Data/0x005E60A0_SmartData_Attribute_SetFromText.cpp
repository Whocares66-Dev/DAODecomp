#include "SmartData/Attribute.h"

namespace String {
void __cdecl ToFloat(void* text, float* value);  // 0x00458470; no header declares it
}

// FUNCTION: 0x005E60A0
template <>
void SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    float value = Get();
    String::ToFloat(text, &value);
    Set(value);
}
