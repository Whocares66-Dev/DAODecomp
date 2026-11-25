#include "Stub.h"

void __cdecl FormatBoolToWString(bool* value, void* out);

#include "SmartData/Attribute.h"

// FUNCTION: 0x00489C80
template <>
void* SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    unsigned char b = ((Stub*)this)->GetByte_0xC();
    FormatBoolToWString((bool*)&b, out);
    return out;
}
