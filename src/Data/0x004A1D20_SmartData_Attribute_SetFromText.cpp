#include "SmartData/Attribute.h"

namespace SmartData {
template <class T> void __cdecl StringToValue(const ECBase::ECString& text, T* value);  // <short> 0x004A06C0
}

// FUNCTION: 0x004A1D20
template <>
void SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    short value = Get();
    StringToValue<short>(*(const ECBase::ECString*)text, &value);
    Set(value);
}
