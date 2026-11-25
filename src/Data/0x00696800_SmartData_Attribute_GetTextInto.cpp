#include "ECBase/ECString.h"
#include "SmartData/ExternalStorage.h"
#include "SmartData/Attribute.h"

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification> ExternalStringAttribute;

// FUNCTION: 0x00696800
template <>
void* ExternalStringAttribute::GetTextInto(void* out)
{
    *(ECBase::ECString*)out = *Get();
    return out;
}