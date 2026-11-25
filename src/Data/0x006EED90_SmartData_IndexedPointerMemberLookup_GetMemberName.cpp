class PlotGroup;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006EED90
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PlotGroup*>>::GetMemberName(ECBase::ECDynArray<PlotGroup*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
