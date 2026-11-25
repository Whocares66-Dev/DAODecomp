#include "SmartData/Attribute.h"
#include "CClientExoApp.h"
#include "CCObject.h"

// FUNCTION: 0x0060C320
template <>
int SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberCount()
{
    unsigned int id = this->value;
    CCObject* object = g_clientExoApp->GetObjectById(id);
    if (object != 0) {
        SmartData::SmartObject* members = object;
        return members->GetMemberCount();
    }
    return 0;
}
