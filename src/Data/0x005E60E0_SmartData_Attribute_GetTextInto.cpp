#include <string>
#include "SmartData/Attribute.h"
// Candidate for 0x005E60E0 SmartData::Attribute<float,...>::GetTextInto.



#include "Stub.h"

namespace String {
void __cdecl FromFloat(float* value, void* textOut);
}



// FUNCTION: 0x005E60E0
template <>
void* SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    float f = ((Stub*)this)->GetFloat_0xC();
    String::FromFloat(&f, out);
    return out;
}
