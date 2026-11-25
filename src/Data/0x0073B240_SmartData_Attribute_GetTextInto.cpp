#include <string>
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"


#include "Stub.h"

namespace SmartData {

void __cdecl ConvertBoolToString(const unsigned char* value, void* outString);

}

// FUNCTION: 0x0073B240
template <>
void* SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    unsigned char b = ((Stub*)this)->GetByte_0xC();
    SmartData::ConvertBoolToString(&b, out);
    return out;
}
