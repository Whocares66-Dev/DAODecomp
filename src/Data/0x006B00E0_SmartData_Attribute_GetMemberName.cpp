#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ShortAttribute;
typedef SmartData::Attribute<ECBase::ECDynArray<ShortAttribute>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ShortAttributeArray;

// FUNCTION: 0x006B00E0
template <>
void* ShortAttributeArray::GetMemberName(unsigned int key)
{
    return SmartData::IndexedMemberLookup<ECBase::ECDynArray<ShortAttribute> >::GetMemberName(GetValueAddress(), key);
}