#include "ECBase/ECString.h"
#include <windows.h>

struct HeroInfo;

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* items;
};
}

namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x006CDA80
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<HeroInfo*> >::GetMemberName(void* array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
