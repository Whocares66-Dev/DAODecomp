#include "SmartData/Attribute.h"
#include "CClientExoApp.h"
#include "CCObject.h"

// FUNCTION: 0x0060C2C0
template <>
unsigned int SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberId(void* name)
{
    CCObject* object = g_clientExoApp->GetObjectById(Get());
    if (object != 0) {
        SmartData::SmartObject* members = object;
        return members->GetMemberId(name);
    }
    return 0;
}
