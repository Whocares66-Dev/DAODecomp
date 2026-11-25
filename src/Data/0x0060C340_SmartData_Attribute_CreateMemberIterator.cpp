#include "CClientExoApp.h"
#include "CCObject.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x0060C340
template <>
void* SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    unsigned int id = this->value;
    CCObject* object = g_clientExoApp->GetObjectById(id);
    if (object != 0) {
        return object->CreateMemberIterator();
    }
    return 0;
}
