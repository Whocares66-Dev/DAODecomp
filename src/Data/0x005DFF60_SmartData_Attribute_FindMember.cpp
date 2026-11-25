#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/NullAttribute.h"

// FUNCTION: 0x005DFF60
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int index)
{
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >* members = GetValueAddress();
    if (index < members->InlineSize()) {
        return &(*members)[index];
    }
    return &SmartData::g_nullAttribute;
}
