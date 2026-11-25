class PlotItems;
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x0073F960
template<>
void* SmartData::IndexedPointerMemberLookup<PlotItems>::GetMemberName(PlotItems* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
