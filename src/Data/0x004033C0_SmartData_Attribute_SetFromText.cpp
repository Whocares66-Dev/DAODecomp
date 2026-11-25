#include "SmartData/Attribute.h"

#pragma inline_depth(0)
// FUNCTION: 0x004033C0
template <>
void SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    ECBase::ECString local(*GetValueAddress());
    local = *(const ECBase::ECString*)text;
    Set(local);
}
