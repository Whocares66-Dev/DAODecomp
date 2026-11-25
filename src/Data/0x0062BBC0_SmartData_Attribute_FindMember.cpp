#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/NullAttribute.h"

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttribute;
typedef ECBase::ECDynArray<IntAttribute> IntArray;

// FUNCTION: 0x0062BBC0
template<>
void* SmartData::Attribute<IntArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int token)
{
    IntArray* array = GetValueAddress();
    if (array->InlineSize() > token) {
        return &(*array)[token];
    }
    return &SmartData::g_nullAttribute;
}
