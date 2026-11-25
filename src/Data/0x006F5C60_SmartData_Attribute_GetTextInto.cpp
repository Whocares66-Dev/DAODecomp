#include "SmartData/Attribute.h"

namespace Convert {
void __cdecl Uint16ToString(unsigned short* value, void* outString);
}

// FUNCTION: 0x006F5C60
template <>
void* SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    unsigned short value = Get();
    Convert::Uint16ToString(&value, out);
    return out;
}
