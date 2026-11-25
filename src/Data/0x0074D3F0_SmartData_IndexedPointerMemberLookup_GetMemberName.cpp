class ItemRepository;
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x0074D3F0
template<>
void* SmartData::IndexedPointerMemberLookup<ItemRepository>::GetMemberName(ItemRepository* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
