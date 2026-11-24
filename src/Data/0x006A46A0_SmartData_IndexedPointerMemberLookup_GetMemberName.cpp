#include "ECBase/ECString.h"
#include <windows.h>

class Equipment;

namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* container, unsigned int index);
};

template<> class IndexedPointerMemberLookup<Equipment> {
public:
    void* GetMemberName(void* container, unsigned int index);
};
}

// FUNCTION: 0x006A46A0
void* SmartData::IndexedPointerMemberLookup<Equipment>::GetMemberName(void* container, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
