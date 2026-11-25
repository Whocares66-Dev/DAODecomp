#include "SmartData/Attribute.h"

// FUNCTION: 0x005C5C20
SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >& value)
    : InternalStorage<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > >(value)
{
}
