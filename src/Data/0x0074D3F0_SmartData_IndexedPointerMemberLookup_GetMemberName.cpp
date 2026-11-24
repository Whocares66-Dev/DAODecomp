#include "ECBase/ECString.h"
#include <windows.h>

namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* container, unsigned int index);
};
}

class ItemRepository;

// FUNCTION: 0x0074D3F0
void* SmartData::IndexedPointerMemberLookup<ItemRepository>::GetMemberName(void* container, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
