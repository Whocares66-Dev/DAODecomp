#include "ECBase/ECString.h"
#include <windows.h>

namespace SmartData {
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* container, unsigned int index);
};
}

// FUNCTION: 0x007AE9D0
void* SmartData::IndexedPointerMemberLookup::GetMemberName(void* container, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
