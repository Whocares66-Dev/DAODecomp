#include "SmartData/Attribute.h"

// FUNCTION: 0x00408240
void* SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int id)
{
    return NamedMemberLookup<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > >::FindMember(GetValueAddress(), id);
}
