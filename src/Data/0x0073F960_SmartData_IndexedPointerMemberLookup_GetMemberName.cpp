#include "ECBase/ECString.h"
class PlotItems;

namespace SmartData {
template<class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x0073F960
template<>
void* SmartData::IndexedPointerMemberLookup<PlotItems>::GetMemberName(void* array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
