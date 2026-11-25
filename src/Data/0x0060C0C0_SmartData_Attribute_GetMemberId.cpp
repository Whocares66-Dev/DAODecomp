#include "SmartData/Attribute.h"
#include "AbilityInstance.h"

// FUNCTION: 0x0060C0C0
template <>
unsigned int SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberId(void* name)
{
    AbilityInstance* ability = Get();
    if (ability != 0) {
        return static_cast<SmartData::IAttribute&>(*ability).GetMemberId(name);
    }
    return 0;
}
