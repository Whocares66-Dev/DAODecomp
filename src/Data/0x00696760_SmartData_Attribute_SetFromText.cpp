#include "ECBase/ECString.h"
#include "SmartData/ExternalStorage.h"
#include "SmartData/Attribute.h"

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification> ExternalStringAttribute;

// FUNCTION: 0x00696760
template <>
void ExternalStringAttribute::SetFromText(void* text)
{
    ECBase::ECString local(*Get());
    local = *(ECBase::ECString*)text;
    Set(local);
}