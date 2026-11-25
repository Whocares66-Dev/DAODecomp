#include "SmartData/Attribute.h"

// FUNCTION: 0x005D7060
template <>
void* SmartData::Attribute<unsigned int, SmartData::ExplicitObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int id)
{
    return ExplicitObjectIDMemberLookup<unsigned int>::GetMemberName(&id, id);
}
