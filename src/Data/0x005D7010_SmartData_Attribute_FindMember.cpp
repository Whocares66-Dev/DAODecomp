#include "SmartData/Attribute.h"
#include "SmartData/NullAttribute.h"
#include "CClientExoApp.h"
#include "CCObject.h"

// FUNCTION: 0x005D7010
template <>
void* SmartData::Attribute<unsigned int, SmartData::ExplicitObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int id)
{
    CCObject* object = g_clientExoApp->GetObjectById(id);
    if (object != 0) {
        return static_cast<IAttribute*>(object);
    }
    return &g_nullAttribute;
}
