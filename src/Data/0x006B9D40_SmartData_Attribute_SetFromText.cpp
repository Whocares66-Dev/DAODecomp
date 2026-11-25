#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ShortAttribute;
typedef SmartData::Attribute<ECBase::ECDynArray<ShortAttribute>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ShortAttributeArray;

// FUNCTION: 0x006B9D40
template <>
void ShortAttributeArray::SetFromText(void* text)
{
    ECBase::ECDynArray<ShortAttribute> tmp(*GetValueAddress());
    SmartData::ArrayFromText(text, &tmp);
    Set(tmp);
}