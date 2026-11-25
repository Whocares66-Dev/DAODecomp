#include "SmartData/Attribute.h"
class AbilityInstance;

void __cdecl IntegerToECString(int value, void* out);

// FUNCTION: 0x005C7450
template <>
void* SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    IntegerToECString((int)Get(), out);
    return out;
}
