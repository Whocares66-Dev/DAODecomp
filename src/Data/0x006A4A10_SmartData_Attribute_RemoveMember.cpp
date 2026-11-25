#include "AbilityInstance.h"

// FUNCTION: 0x006A4A10
template <>
void SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RemoveMember(unsigned int key)
{
    AbilityInstance** p = GetValueAddress();
    if (*p != 0) {
        (*p)->RemoveMember(key);
    }
    this->NotifyObservers();
}