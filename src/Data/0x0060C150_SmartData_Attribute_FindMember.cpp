#include "SmartData/Attribute.h"
#include "CClientExoApp.h"
#include "CCObject.h"
#include "SmartData/NullAttribute.h"

// FUNCTION: 0x0060C150
template <>
void* SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int token)
{
    CCObject* object = g_clientExoApp->GetObjectById(*GetValueAddress());
    if (object != 0) {
        return ((Stub*)&static_cast<SmartData::IAttribute&>(*object))->CallVirtualSlot0(token);
    }
    return &SmartData::g_nullAttribute;
}
