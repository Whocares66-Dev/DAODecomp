#include "ECBase/ECString.h"
#include <windows.h>

namespace SmartData {
class IndexedMemberLookup {
public:
    static void* __stdcall GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x006F0C70
void* __stdcall SmartData::IndexedMemberLookup::GetMemberName(void* array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
