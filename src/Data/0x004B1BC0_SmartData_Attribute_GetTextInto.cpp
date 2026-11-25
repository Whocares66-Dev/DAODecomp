#include "SmartData/Attribute.h"

void __cdecl FormatUIntToWString(unsigned int* value, void* outString);

// FUNCTION: 0x004B1BC0
template <>
void* SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    unsigned int v = Get();
    FormatUIntToWString(&v, out);
    return out;
}
