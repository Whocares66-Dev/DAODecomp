#include "ECBase/ECString.h"
#include <windows.h>

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
};
}

class Tutorial;

namespace SmartData {
template<class K> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x006937A0
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Tutorial*> >::GetMemberName(void* array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
