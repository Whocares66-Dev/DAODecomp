#include "SmartData/Attribute.h"

// FUNCTION: 0x00408260
void* SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return NamedMemberLookup<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > >::GetMemberName(GetValueAddress(), key);
}
