#include "ECBase/ECString.h"
#include <windows.h>

class PlotTip;
namespace ECBase {
template<class T> class ECDynArray;
}

namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x006EFDB0
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PlotTip*> >::GetMemberName(void* array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
