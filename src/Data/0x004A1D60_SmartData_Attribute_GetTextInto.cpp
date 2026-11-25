#include "SmartData/Attribute.h"

namespace SmartData {
template <class T> void __cdecl ValueToString(const T* value, void* out);  // <short> 0x004A0770
}

// FUNCTION: 0x004A1D60
template <>
void* SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    short value = Get();
    ValueToString<short>(&value, out);
    return out;
}
