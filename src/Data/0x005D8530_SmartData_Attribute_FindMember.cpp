#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#include "Stub.h"

void __cdecl _invalid_parameter_noinfo();



namespace SmartData {
extern int g_nullAttribute;

}

// FUNCTION: 0x005D8530
template <>
void* SmartData::Attribute<ECBase::ECDynArray<void*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int index)
{
    ECBase::ECDynArray<void*>* arr = (ECBase::ECDynArray<void*>*)((Stub*)this)->GetAddress_0xC();
    if (index < arr->size())
    {
        void*& element = (*arr)[index];
        if (element != 0)
        {
            return (void*)((char*)element + 0x1c);
        }
        return (void*)0;
    }
    return (void*)&SmartData::g_nullAttribute;
}
