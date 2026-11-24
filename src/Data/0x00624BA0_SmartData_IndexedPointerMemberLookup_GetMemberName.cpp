#include "ECBase/ECString.h"
#include <windows.h>

namespace ECBase {
template<class T> class ECDynArray;
}

namespace GUI {
namespace GUICommunityFeatures {
struct tagFilterData;
}
}

namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x00624BA0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*> >::GetMemberName(void* array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
