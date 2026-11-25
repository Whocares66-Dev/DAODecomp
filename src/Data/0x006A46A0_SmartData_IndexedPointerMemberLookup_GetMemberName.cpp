class Equipment;
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006A46A0
template<>
void* SmartData::IndexedPointerMemberLookup<Equipment>::GetMemberName(Equipment* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
