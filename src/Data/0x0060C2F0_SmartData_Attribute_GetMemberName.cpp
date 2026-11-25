#include "SmartData/Attribute.h"
#include "CClientExoApp.h"
#include "CCObject.h"

extern ECBase::ECString g_emptyString;  // 0x00C2BE00

// FUNCTION: 0x0060C2F0
template <>
void* SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    CCObject* object = g_clientExoApp->GetObjectById(Get());
    if (object != 0) {
        SmartData::SmartObject* members = object;
        return members->GetMemberName(key);
    }
    return &g_emptyString;
}
