class PlotTip;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006EFDB0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PlotTip*>>::GetMemberName(ECBase::ECDynArray<PlotTip*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
