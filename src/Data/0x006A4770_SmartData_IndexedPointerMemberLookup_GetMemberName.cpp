class Inventory;
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006A4770
template<>
void* SmartData::IndexedPointerMemberLookup<Inventory>::GetMemberName(Inventory* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
