#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x004B0F80
template <>
void SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    ECBase::ECDynArray<ECBase::ECString> value(*GetValueAddress());
    ArrayFromText(text, &value);
    Set(value);
}
