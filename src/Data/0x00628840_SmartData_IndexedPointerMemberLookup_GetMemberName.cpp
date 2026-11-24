#include "ECBase/ECString.h"
#include <windows.h>

class Alert;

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

// FUNCTION: 0x00628840
template<class T>
void* SmartData::IndexedPointerMemberLookup<T>::GetMemberName(void* array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}

void* Instantiate_0x00628840(void* a, unsigned int i)
{
    SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Alert*> > lookup;
    return lookup.GetMemberName(a, i);
}
