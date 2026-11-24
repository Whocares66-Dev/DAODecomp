#include "ECBase/ECString.h"
#include <windows.h>

class PartyPickerEntry;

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

template<> class IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry*> > {
public:
    void* GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x00632360
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry*> >::GetMemberName(void* array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
