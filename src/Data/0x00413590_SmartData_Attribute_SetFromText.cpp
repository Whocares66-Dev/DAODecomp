#include "SmartData/Attribute.h"

typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> > AttributeMembers;

// FUNCTION: 0x00413590
void SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    AttributeMembers members(*GetValueAddress());
    MembersFromString(text, &members);
    Set(&members);
}
