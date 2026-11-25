class AbilityInstance;

#include "SmartData/Attribute.h"

// FUNCTION: 0x0073F820
template <>
void SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    Set(Get());
}
