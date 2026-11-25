#include "AbilityInstance.h"

// FUNCTION: 0x006A4590
template <>
void* SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    AbilityInstance* o = this->value;
    if (o != 0) {
        return o->GetOwner();
    }
    return 0;
}