#include "AbilityInstance.h"

// FUNCTION: 0x006A4A40
template <>
unsigned char SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetMemberName(void* name, unsigned int key)
{
    AbilityInstance** p = GetValueAddress();
    if (*p != 0) {
        return (*p)->SetMemberName(name, key);
    }
}