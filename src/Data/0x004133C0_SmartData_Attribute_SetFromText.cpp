struct String {
    static void TextToInt(void* text, int* value);
};

#include "SmartData/Attribute.h"

// FUNCTION: 0x004133C0
template <>
void SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    int value = Get();
    String::TextToInt(text, &value);
    Set(value);
}
