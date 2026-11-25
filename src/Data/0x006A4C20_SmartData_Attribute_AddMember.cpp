#include "AbilityInstance.h"

// FUNCTION: 0x006A4C20
template <>
void SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::AddMember(unsigned int key, void* value)
{
    AbilityInstance** p = GetValueAddress();
    if (*p != 0) {
        (*p)->AddMember(key, value);
    }
    this->NotifyObservers();
}