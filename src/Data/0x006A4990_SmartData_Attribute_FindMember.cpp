#include "AbilityInstance.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#include "Stub.h"


namespace SmartData {
extern int g_nullAttribute;

}

// FUNCTION: 0x006A4990
template <>
void* SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int token)
{
    int* p = (int*)((Stub*)this)->GetAddress_0xC();
    if (*p != 0) {
        return ((Stub*)(*p + 0x1c))->CallVirtualSlot0(token);
    }
    return &g_nullAttribute;
}
