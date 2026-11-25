#include "SmartData/Attribute.h"
#include "CClientExoApp.h"

// FUNCTION: 0x005D7040
template <>
int SmartData::Attribute<unsigned int, SmartData::ExplicitObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::HasMember(unsigned int id)
{
    return g_clientExoApp->GetObjectById(id) != 0;
}
