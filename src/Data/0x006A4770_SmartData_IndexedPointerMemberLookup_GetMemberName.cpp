#include "ECBase/ECString.h"
#include <windows.h>

class Inventory;

namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* container, unsigned int index);
};
}

// FUNCTION: 0x006A4770
template<class T>
void* SmartData::IndexedPointerMemberLookup<T>::GetMemberName(void* container, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}

void* f_instantiate_6A4770(SmartData::IndexedPointerMemberLookup<Inventory>* p, void* c, unsigned int i)
{
    return p->GetMemberName(c, i);
}
