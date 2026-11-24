#include "ECBase/ECString.h"
#include <windows.h>

namespace GUI {
class HighlightInfo;
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* data;
};
}

namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x0060FCD0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::HighlightInfo*> >::GetMemberName(void* array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
