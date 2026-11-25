#include "CCCreature.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#include "Stub.h"

void __cdecl _invalid_parameter_noinfo();




namespace SmartData {
extern int g_nullAttribute;

}

// FUNCTION: 0x00631CC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int token)
{
    ECBase::ECDynArray<CCCreature*>* arr = (ECBase::ECDynArray<CCCreature*>*)((Stub*)this)->GetAddress_0xC();
    if (token < arr->size())
    {
        CCCreature*& element = (*arr)[token];
        if (element != 0)
        {
            return (void*)((char*)element + 0x34);
        }
        return (void*)0;
    }
    return (void*)&SmartData::g_nullAttribute;
}
