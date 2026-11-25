class Backpack;
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x0073F870
template<>
void* SmartData::IndexedPointerMemberLookup<Backpack>::GetMemberName(Backpack* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
