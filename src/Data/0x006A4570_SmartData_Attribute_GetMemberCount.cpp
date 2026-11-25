#include "AbilityInstance.h"

// FUNCTION: 0x006A4570
template <>
int SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberCount()
{
    AbilityInstance* p = this->value;
    if (p != 0)
        return p->GetMemberCount();
    return 0;
}