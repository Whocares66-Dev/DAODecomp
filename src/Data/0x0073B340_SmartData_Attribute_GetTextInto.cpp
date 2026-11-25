#include "SmartData/Attribute.h"
namespace String {
void __cdecl FromFloat(float* value, void* textOut);
}



// FUNCTION: 0x0073B340
template <>
void* SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    float v = Get();
    String::FromFloat(&v, out);
    return out;
}
